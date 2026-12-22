// Hot batch 297: seventy-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (a cost product, a spline sample, a code-table search, a capped 64-bit read and state resets).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_297 {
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

void func_088CFB14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x8u), G[31]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[17] = G[5]; G[16] = G[4]; put_float(rt, frame.at(0x18u), F[22]); put_float(rt, frame.at(0x14u), F[21]); put_float(rt, frame.at(0x10u), F[20]); G[5] = word(rt, G[4] + 0x10u); F[20] = float_at(rt, G[4] + 0x144u); G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088DA788u); F[12] = F[20]; F[13] = float_at(rt, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x088CFA9Cu); F[22] = F[0]; F[12] = float_at(rt, G[16] + 0x140u); G[4] = G[16]; call_here(rt, ctx, 0x088CF414u); F[12] = F[22]; G[4] = G[16]; put_float(rt, G[16] + 0x114u, F[0]); call_here(rt, ctx, 0x088CF4ACu); put_float(rt, G[16] + 0x120u, F[0]); G[2] = word(rt, G[17]); G[3] = word(rt, G[2] + 0x1Cu); G[4] = G[17]; call_here(rt, ctx, G[3]); F[12] = F[0]; G[4] = G[16]; call_here(rt, ctx, 0x088CF4F8u); put_float(rt, G[16] + 0x118u, F[0]); G[4] = G[16]; call_here(rt, ctx, 0x088CF554u); F[2] = float_at(rt, G[16] + 0x120u); F[1] = float_at(rt, G[16] + 0x114u); F[3] = float_at(rt, G[16] + 0x118u); put_float(rt, G[16] + 0x11Cu, F[0]); F[1] = F[1] * F[2]; F[2] = 0.0f; F[1] = F[1] * F[3]; F[21] = F[0] * F[1]; G[1] = 0x447A0000u; F[0] = 1000.0f; G[1] = 0x3C88AB7Cu; F[1] = std::bit_cast<float>(G[1]); F[0] = F[21] * F[0]; F[20] = F[0] * F[1]; G[4] = G[17]; if (F[2] < F[20]) { G[2] = word(rt, G[17]); G[3] = word(rt, G[2] + 0x1Cu); call_here(rt, ctx, G[3]); F[14] = F[0]; F[12] = F[21]; F[13] = F[22]; G[4] = G[16]; call_here(rt, ctx, 0x088CF5F4u); F[0] = F[20]; } else { F[20] = F[2]; put(rt, G[16] + 0xBCu, 0u); F[0] = F[20]; } F[22] = float_at(rt, frame.at(0x18u)); F[21] = float_at(rt, frame.at(0x14u)); F[20] = float_at(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } } }
// The body of 0x088D12AC after its early-out (self+0x18 zero): looks up the record for (owner, key) and, when its count is above
// zero and self's float passes a ratio test on that count, clears the +0x10 word of the records it finds. Returns v0 as the asm does.
u32 scan_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 self, u32 owner, u32 key, u32 target) {
    const u32 pending = word(rt, self + 0x18u);
    if (pending != 0u) return pending;
    const u32 record = call_set(rt, ctx, 0x088DA588u, {owner, key});
    if (record == 0u) return 0u;
    const u32 count = word(rt, record + 0x10u);
    if (static_cast<s32>(count) <= 0) return count;
    ctx.fpr[12] = 0.0f;
    ctx.fpr[13] = float_at(rt, self);
    const u32 status = call_set(rt, ctx, 0x088FB100u, {target, 0u});
    // The count is read again after the call, as the asm does.
    const float scaled = (static_cast<float>(static_cast<s32>(word(rt, record + 0x10u))) / 3.6f) * 3.0f;
    if (!(ctx.fpr[0] <= scaled)) return status;
    const u32 first = call_set(rt, ctx, 0x088D6358u, {owner + 4u});
    ctx.gpr[3] = 1u;
    if (first == 1u) {
        put(rt, record + 0x10u, 0u);
        return 1u;
    }
    const u32 second = call_set(rt, ctx, 0x088D6358u, {owner + 4u});
    ctx.gpr[3] = 6u;
    if (second != 6u) return second;
    if (call_set(rt, ctx, 0x088DB2C8u, {owner, key}) == 0u) return 0u;
    const u32 n = call_set(rt, ctx, 0x088D9F80u, {owner});
    if (static_cast<s32>(n) <= 0) return n;
    u32 last = 0u;
    for (u32 i = 0u; i < n; ++i) {
        last = call_set(rt, ctx, 0x088DA588u, {owner, i});
        if (last != 0u) put(rt, last + 0x10u, 0u);
    }
    return last;
}

// 0x088D12AC (a0 = self, a1 = owner, a2 = key, a3 = target): see scan_records.
void func_088D12AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}, {19, 0xCu}, {20, 0x10u}, {31, 0x14u}});
    ctx.gpr[2] = scan_records(rt, ctx, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]);
}
void func_088DE740(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x0u), G[16]); G[5] = 0u; G[6] = 0u; G[7] = 0xFFFFFFFFu; G[20] = 1u; G[19] = 0u; G[18] = 0u; G[17] = G[4]; call_here(rt, ctx, 0x088D6FD4u); while (true) { G[4] = G[17]; call_here(rt, ctx, 0x088D9F80u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] = 1u; G[6] = 0u; G[4] = G[17]; G[18] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[17] + 0xC0u); G[16] = G[19] + G[2]; call_here(rt, ctx, 0x088DE24Cu); G[3] = load8(G[16] + 0x2B4u); G[4] = G[16]; G[19] += 0x2F8u; if (G[3] != 0u) { call_here(rt, ctx, 0x088E85E8u); G[4] = G[17]; if (G[2] != 0u) { put(rt, G[16] + 0x2C8u, G[20]); G[6] = word(rt, G[17] + 0x90u); G[7] = word(rt, G[17] + 0x94u); call_here(rt, ctx, 0x088D9C24u); put(rt, G[16] + 0x2D0u, G[2]); put(rt, G[16] + 0x2D4u, G[3]); store8(G[16] + 0x2B4u, 0u); } } G[4] = G[17]; G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x088D9BBCu); } G[4] = word(rt, G[17] + 0x594u); if (G[4] != 0u) call_here(rt, ctx, 0x088E7690u); G[4] = G[17]; G[5] = 3u; call_here(rt, ctx, 0x088DC1B8u); G[4] = word(rt, G[17] + 0x148u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x6Cu); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17] + 0x14Cu); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); } store8(G[17] + 0x21u, 0u); store8(G[17] + 0x1Eu, 0u); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
void func_088EAC34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x260u); put(rt, frame.at(0x254u), G[21]); put(rt, frame.at(0x250u), G[20]); put(rt, frame.at(0x258u), G[31]); put(rt, frame.at(0x24Cu), G[19]); put(rt, frame.at(0x248u), G[18]); put(rt, frame.at(0x244u), G[17]); put(rt, frame.at(0x240u), G[16]); G[20] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x9Cu); G[21] = G[5] & 0xFFu; call_here(rt, ctx, G[2]); G[5] = 0u; G[6] = 0x234u; G[4] = frame.at(0u); G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B36018u); G[4] = word(rt, G[20] + 0xA8u); call_here(rt, ctx, 0x08B08A88u); G[4] = word(rt, G[20] + 0xA8u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08B089F8u); G[5] = 0x08C89F2Cu; G[6] = 0x20u; G[4] = frame.at(5u); store8(frame.at(4u), G[2]); call_here(rt, ctx, 0x08B7C830u); call_here(rt, ctx, 0x088D4808u); G[4] = word(rt, G[20] + 0xA8u); G[18] = G[2]; call_here(rt, ctx, 0x08B08AC0u); G[5] = G[2]; G[6] = G[18]; G[4] = frame.at(0x25u); call_here(rt, ctx, 0x08B79A88u); G[4] = word(rt, G[20] + 0xA8u); put(rt, frame.at(0x228u), G[18]); call_here(rt, ctx, 0x08B08A70u); G[17] = word(rt, G[20] + 0x538u); store16(frame.at(0x22Cu), G[2]); put(rt, frame.at(0x230u), G[20]); G[16] = word(rt, G[20] + 0xA8u); G[2] = word(rt, G[17]); G[4] = G[16]; G[19] = word(rt, G[2] + 0x28u); call_here(rt, ctx, 0x08B08AC0u); G[7] = G[2]; G[4] = G[17]; G[5] = frame.at(0u); G[6] = G[16]; G[8] = G[18]; G[9] = G[21]; call_here(rt, ctx, G[19]); G[3] = 0u; if (G[2] != 0u) { G[3] = 1u; put(rt, G[20] + 0x574u, 0u); put(rt, G[20] + 0x560u, 0u); put(rt, G[20] + 0x564u, 0u); put(rt, G[20] + 0x568u, 0u); put(rt, G[20] + 0x570u, 0u); } } G[2] = G[3]; G[21] = word(rt, frame.at(0x254u)); G[20] = word(rt, frame.at(0x250u)); G[19] = word(rt, frame.at(0x24Cu)); G[18] = word(rt, frame.at(0x248u)); G[17] = word(rt, frame.at(0x244u)); G[16] = word(rt, frame.at(0x240u)); }  } }
// 0x08907910 (a0 = a table of 0x10-byte rows with its count in word +0, f12 = a float; f0 = the interpolated float): the row pair is chosen from the count and
// the float. Below 2 rows the single row is 0 with its neighbour -1 (count 1) or 2 with 0 (0 rows). Otherwise the floats at base +0x14, +0x24, +0x34, … are
// searched for the first above f12: the found step i gives rows i (at base + (i << 4)) and i - 1 (at base + ((2 i) << 3)), and a float below all of them gives
// the last pair (count - 1, count - 2). The two rows' +4 words are the span's ends: the difference, 1.0 when it is zero, plus the two rows' +8 and +0xC words
// and the +0x10 word of the first feed a cubic (the -2.0 and 3.0 coefficients), added to the second row's +8 word times the span.
void func_08907910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const float value = ctx.fpr[12];
    const u32 count = word(rt, base);
    u32 low_index, high_index;
    if (static_cast<s32>(count) < 2) {
        if (count == 1u) {
            low_index = 0u;
            high_index = 0xFFFFFFFFu;
        } else {
            low_index = 2u;
            high_index = 0u;
        }
    } else {
        u32 position = count - 1u;
        u32 cursor = base + 0x14u;
        for (u32 step = 1u; step < count; ++step) {
            if (value < float_at(rt, cursor)) {
                position = step;
                break;
            }
            cursor += 0x10u;
        }
        low_index = position << 1u;
        high_index = position - 1u;
    }
    const u32 high = base + (high_index << 4u);
    const u32 low = base + (low_index << 3u);
    const float high_begin = float_at(rt, high + 0x4u);
    const float low_begin = float_at(rt, low + 0x4u);
    float span = low_begin - high_begin;
    if (span == 0.0f) span = 1.0f;
    const float high_start = float_at(rt, high + 0x8u);
    const float low_start = float_at(rt, low + 0x8u);
    const float offset = value - high_begin;
    const float control = float_at(rt, high + 0x10u);
    const float slope = low_start - high_start;
    const float low_end = float_at(rt, low + 0xCu);
    const float t = offset / span;
    const float slope_t = slope / span;
    const float doubled = psp_mul(control, -2.0f);
    const float sum = control + low_end;
    const float doubled_t = doubled - low_end;
    const float scaled = psp_mul(slope_t, -2.0f);
    const float triple = psp_mul(slope_t, 3.0f);
    const float a = sum + scaled;
    const float b = doubled_t + triple;
    const float c = psp_mul(t, a);
    const float d = b + c;
    const float e = psp_mul(t, d);
    const float f = control + e;
    const float g = psp_mul(t, f);
    ctx.fpr[0] = high_start + psp_mul(span, g);
}
// Binary search of a code table at `base` (`count` rows of 8 bytes, sorted by (length, code): length byte at +0, value byte at
// +1, code word at +4) for (length, code). On a hit `value` is the row's value byte. `probed` gets the value byte of each row read.
bool find_code_row(psprecomp::Runtime &rt, u32 base, u32 count, u32 length, u32 code, u32 &value, u32 &probed) {
    u32 low = 0xFFFFFFFFu;
    u32 high = count;
    while (true) {
        const u32 mid = sra(low + high, 1u);
        const u32 row = base + (mid << 3u);
        const u32 row_length = static_cast<u32>(load8(row));
        const u32 row_code = word(rt, row + 4u);
        const u32 row_value = static_cast<u32>(load8(row + 1u));
        probed = row_value;
        if (row_length == length && row_code == code) {
            value = row_value;
            return true;
        }
        const bool below = row_length < length || (row_length == length && row_code < code);
        if (below) low = mid;
        else high = mid;
        if (high == low + 1u) return false;
    }
}

// The code search shared by 0x089382B0 and 0x0893923C (they differ only in the table and row offsets of self). For each length
// from 9 to 32 the code is the low `length` bits of a1; the first length whose (length, code) row exists stores that row's value
// byte at a2 and returns the length. Otherwise it returns 0. v1 is the value byte of the last row read.
u32 search_code_table(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 self, u32 table_at, u32 base_at) {
    const u32 bits = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 count = word(rt, word(rt, self + table_at) + 4u);
    const u32 base = word(rt, self + base_at);
    u32 probed = 0u;
    for (u32 length = 9u; length < 0x21u; ++length) {
        const u32 code = bits & ((1u << (length & 31u)) - 1u);
        u32 value = 0u;
        if (find_code_row(rt, base, count, length, code, value, probed)) {
            store8(out, value);
            ctx.gpr[3] = probed;
            return length;
        }
    }
    ctx.gpr[3] = probed;
    return 0u;
}

// 0x089382B0: code search over the table at self+0x10 with rows at self+0x18 (see search_code_table).
void func_089382B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[24] = 9u; G[25] = 0u; G[21] = 0x21u; G[20] = 1u; G[19] = G[6]; G[18] = G[5]; G[2] = word(rt, G[4] + 0x10u); G[16] = word(rt, G[4] + 0x18u); G[17] = word(rt, G[2] + 4u); bool found = false; while (true) { G[2] = G[20] << (G[24] & 31u); G[2] -= 1u; G[2] &= G[18]; G[4] = 0u; G[3] = 0u; G[10] = G[2]; G[11] = G[24]; G[15] = G[24]; G[13] = G[17]; G[14] = 0xFFFFFFFFu; while (true) { G[2] = G[14] + G[13]; G[12] = sra(G[2], 1); G[7] = G[12] << 3; G[7] += G[16]; G[3] = load8(G[7]); G[4] = word(rt, G[7] + 4u); G[8] = G[4]; G[6] = G[3]; G[9] = G[6]; G[2] = G[6] < G[11] ? 1u : 0u; G[3] = load8(G[7] + 1u); if (G[8] == G[10] && G[6] == G[11]) { store8(G[19], G[3]); found = true; break; } if (G[2] != 0u || (G[9] == G[11] && G[8] < G[10])) G[14] = G[12]; else G[13] = G[12]; G[2] = G[14] + 1u; if (G[13] == G[2]) break; } if (found) break; G[4] = G[24] + 1u; G[2] = G[4] < G[24] ? 1u : 0u; G[5] = G[2] + G[25]; G[24] = G[4]; G[25] = G[5]; if (G[21] == G[4] && G[5] == 0u) { G[15] = 0u; break; } } G[2] = G[15]; G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// 0x0893923C: the same code search as 0x089382B0, over the table at self+0xC with rows at self+0x14.
void func_0893923C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}, {19, 0xCu}, {20, 0x10u}, {21, 0x14u}});
    ctx.gpr[2] = search_code_table(rt, ctx, ctx.gpr[4], 0xCu, 0x14u);
}
// Copies `words` guest words from `from` to `to`, the copy loops the asm makes through the stack.
void copy_guest_words(psprecomp::Runtime &rt, u32 from, u32 to, unsigned words) {
    for (unsigned i = 0; i < words; ++i) put(rt, to + 4u * i, word(rt, from + 4u * i));
}

// 0x08939044 (a0 unused, a1 = a list owner, a2 = output, a3 = a limit): copies a 15-word block from a call's result buffer
// (sp+0x80) to sp+0, calls 0x08B10170 with the block at sp+0xC0 when its count word is zero and a3 is not below its second
// word, and copies that buffer to sp+0x40. Returns a2 when the call runs, else 0.
void func_08939044(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x120u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x100u}, {17, 0x104u}, {18, 0x108u}, {19, 0x10Cu}, {31, 0x110u}});
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    ctx.gpr[4] = frame.at(0x80u);
    call_here(rt, ctx, 0x08B0EC60u);
    copy_guest_words(rt, frame.at(0x80u), frame.at(0x0u), 15u);
    const u32 count = word(rt, frame.at(0x14u));
    ctx.gpr[3] = count;
    u32 result = 0u;
    if (count == 0u && !(a3 < word(rt, frame.at(0x10u)))) {
        call_set(rt, ctx, 0x08B10170u, {frame.at(0xC0u), a1, a2, a3, 1u});
        copy_guest_words(rt, frame.at(0xC0u), frame.at(0x40u), 15u);
        ctx.gpr[3] = word(rt, frame.at(0xF0u));
        result = a2;
    }
    ctx.gpr[2] = result;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_297
} // namespace gt::game

#define HOT297(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_297::name, gt::ReturnKind::kind)
// HOT297(0x088CFB14u, func_088CFB14, Float);  // no comparable synthetic case yet
HOT297(0x088D12ACu, func_088D12AC, Word);
// HOT297(0x088DE740u, func_088DE740, Word);  // no comparable synthetic case yet
// HOT297(0x088EAC34u, func_088EAC34, Word);  // no comparable synthetic case yet
HOT297(0x08907910u, func_08907910, Float);
HOT297(0x089382B0u, func_089382B0, Word);
HOT297(0x0893923Cu, func_0893923C, Word);
HOT297(0x08939044u, func_08939044, Word);
