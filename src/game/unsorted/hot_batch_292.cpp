// Hot batch 292: seventy-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (a hex key parse, a bit-stream header, a double unpack, task teardown and a heap sift).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_292 {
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

// 0x08ACA754 (a1 = a hexadecimal key, a2 = a 16-byte destination; a0 and a3 unused): the key's length must be 0x22 or 0x23
// and the key must open with the two bytes at 0x08CB49BC; the destination is then cleared and the digits behind that prefix
// are folded into it two at a time, the digit at an even offset into the high nibble of a byte and the next one into its low
// nibble. v0 = 0 once the whole key is folded, 0x80001000 for a missing argument, 0x80001004 for a wrong length or prefix.
void func_08ACA754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    const u32 destination = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    if (key == 0u || destination == 0u) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    const u32 length = call_set(rt, ctx, 0x08B35F60u, {key});
    if (length - 0x22u >= 2u) {
        ctx.gpr[2] = 0x80001004u;
        return;
    }
    if (call_set(rt, ctx, 0x08B7C598u, {key, 0x08CB49BCu, 2u}) != 0u) {
        ctx.gpr[2] = 0x80001004u;
        return;
    }
    const u32 digits = key + 2u;
    call_set(rt, ctx, 0x08B36018u, {destination, 0u, 0x10u});
    u32 index = 0u;
    while (index < call_set(rt, ctx, 0x08B35F60u, {digits})) {
        u32 nibble = call_set(rt, ctx, 0x08B7E8A4u, {sext(load8(digits + index), 8)}) & 0xFFu;
        const u32 digit = (nibble - 0x30u) & 0xFFu;
        if (digit < 0xAu) {
            nibble = digit;
        } else if (((nibble - 0x61u) & 0xFFu) < 6u) {
            nibble = (nibble - 0x57u) & 0xFFu;
        }
        if (index % 2u == 0u) nibble = (nibble << 4) & 0xFFu;
        const u32 slot = destination + index / 2u;
        store8(slot, load8(slot) + nibble);
        ++index;
    }
    ctx.gpr[2] = 0u;
}
// 0x08B279BC (a0 = a bit-stream object; v0 = 1 when the header was accepted, 0 when one of its fields was refused):
// 0x08B27874 opens the object at timestamp 0, then the object's byte +0x58, the constant 0, 0x08B2797C, the word +0x64 and
// its complement (both halves of each) and finally every byte behind +0x5C up to that word are checked through 0x08B278A0.
void func_08B279BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}});
    call_set(rt, ctx, 0x08B27874u, {object, 0u});
    if (call_set(rt, ctx, 0x08B278A0u, {object, load8(object + 0x58u), 1u}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (call_set(rt, ctx, 0x08B278A0u, {object, 0u, 2u}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (call_set(rt, ctx, 0x08B2797Cu, {object}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 length = word(rt, object + 0x64u);
    const u32 complement = ~length;
    if (call_set(rt, ctx, 0x08B278A0u, {object, length, 8u}) == 0u
        || call_set(rt, ctx, 0x08B278A0u, {object, length >> 8, 8u}) == 0u
        || call_set(rt, ctx, 0x08B278A0u, {object, complement, 8u}) == 0u
        || call_set(rt, ctx, 0x08B278A0u, {object, complement >> 8, 8u}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = 1u;
    for (u32 index = 0u; index != length; ++index) {
        const u32 byte = load8(word(rt, object + 0x5Cu) + index);
        if (call_set(rt, ctx, 0x08B278A0u, {object, byte, 8u}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
}
// 0x08B31E80 (a0 = the object, a1 = a selector, a2 = a 16-byte destination; v0 = 1 when the block was read): the object's virtual +0x64 must
// accept it and its virtual +0x10 must accept it too; a selector of 1 asks 0x08C7AF20(0xB, sp) and of 2 asks 0x08C7AF20(0xC, sp), and a
// non-negative answer copies the 16 bytes it left at sp to the destination and answers 1. Every other case answers 0.
void func_08B31E80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], selector = ctx.gpr[5], destination = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x88u}, {17u, 0x84u}, {16u, 0x80u}, {31u, 0x8Cu}});
    ctx.gpr[18] = selector;
    ctx.gpr[17] = destination;
    ctx.gpr[16] = object;
    u32 answer = 0u;
    if (call_set(rt, ctx, word(rt, word(rt, object) + 0x64u), {object, selector, destination, ctx.gpr[7]}) != 0u
        && call_set(rt, ctx, word(rt, word(rt, object) + 0x10u), {object, selector, 0u, ctx.gpr[7]}) != 0u) {
        const u32 code = selector == 0x1u ? 0xBu : (selector == 0x2u ? 0xCu : 0u);
        if (code != 0u && static_cast<s32>(call_set(rt, ctx, 0x08C7AF20u, {code, frame.at(0u), 0u, ctx.gpr[7]})) >= 0) {
            answer = 1u;
            for (u32 index = 0; index < 0x10u; ++index) store8(destination + index, load8(frame.at(index)));
        }
    }
    ctx.gpr[2] = answer;
}
// 0x08B72314 (a0 = a double split into two little-endian words, a1 = the 0x18-byte unpacking): the sign goes to +0x4, a
// kind code to +0x0 (2 zero, 3 normal, 4 infinity, 1 a signalling NaN, 0 a quiet NaN), the exponent to +0x8 and the 53-bit
// mantissa to +0x10/+0x14; a denormal is shifted left until its top bit is set, one exponent step per shift.
void func_08B72314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 4u);
    const u32 exponent = (high >> 20) & 0x7FFu;
    const u32 high_mantissa = high & 0xFFFFFu;
    put(rt, destination + 4u, high >> 31);
    if (exponent == 0x7FFu) {
        if ((low | high_mantissa) == 0u) {
            put(rt, destination, 4u);
            ctx.gpr[2] = 4u;
            return;
        }
        const u32 quiet = high_mantissa & 0x80000u;
        put(rt, destination, quiet == 0u ? 1u : 0u);
        put(rt, destination + 0x10u, low);
        put(rt, destination + 0x14u, high_mantissa);
        ctx.gpr[2] = quiet == 0u ? 1u : quiet;
        return;
    }
    if (exponent == 0u) {
        if ((low | high_mantissa) == 0u) {
            put(rt, destination, 2u);
            ctx.gpr[2] = 2u;
            return;
        }
        u32 mantissa_high = (high_mantissa << 8) | (low >> 24);
        u32 mantissa_low = low << 8;
        u32 exponent_out = 0xFFFFFC02u;
        u32 result = 0xFFFFFC02u;
        if (mantissa_high <= 0x0FFFFFFFu) {
            do {
                const u32 carry = mantissa_low >> 31;
                const u32 shifted = (mantissa_high << 1) | carry;
                mantissa_low <<= 1;
                mantissa_high = shifted;
                --exponent_out;
            } while (0x0FFFFFFFu >= mantissa_high);
            result = 1u;
        }
        put(rt, destination, 3u);
        put(rt, destination + 8u, exponent_out);
        put(rt, destination + 0x10u, mantissa_low);
        put(rt, destination + 0x14u, mantissa_high);
        ctx.gpr[2] = result;
        return;
    }
    put(rt, destination, 3u);
    put(rt, destination + 8u, exponent - 0x3FFu);
    put(rt, destination + 0x10u, low << 8);
    put(rt, destination + 0x14u, ((high_mantissa << 8) | (low >> 24)) | 0x10000000u);
    ctx.gpr[2] = 3u;
}
void func_08BD6274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC55C8u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[4], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; if (G[2] == 0u) { G[18] = G[16] + 0x34u; call_here(rt, ctx, 0x08B34B24u); G[4] = word(rt, G[18] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x34u); call_here(rt, ctx, G[2]); } put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x34u, 0u); G[4] = G[16]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } else { G[2] = word(rt, G[16] + 0x2Cu); G[19] = 0u; G[18] = 0u; G[2] -= 1u; put(rt, G[16] + 0x2Cu, G[2]); G[3] = word(rt, G[16] + 0x2Cu); if (G[3] == 0u) { G[2] = word(rt, G[16] + 0x34u); if (G[2] != 0u) { G[19] = word(rt, G[16] + 0x38u); G[18] = G[2]; put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); } G[2] = load8(G[16] + 0x30u); if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08B34C1Cu); } } G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); if (G[18] != 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 8u); G[4] = G[18]; call_here(rt, ctx, G[2]); } G[4] = G[19]; if (G[19] != 0u) { G[3] = word(rt, G[19]); G[2] = word(rt, G[3]); G[5] = G[18]; call_here(rt, ctx, G[2]); } } G[4] = G[17]; G[17] = word(rt, frame.at(0x4u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } jump(ctx, 0x08BAEF88u); } }
void func_08BD64D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC5648u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[4], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; if (G[2] == 0u) { G[18] = G[16] + 0x34u; call_here(rt, ctx, 0x08B34B24u); G[4] = word(rt, G[18] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x34u); call_here(rt, ctx, G[2]); } put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x34u, 0u); G[4] = G[16]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } else { G[2] = word(rt, G[16] + 0x2Cu); G[19] = 0u; G[18] = 0u; G[2] -= 1u; put(rt, G[16] + 0x2Cu, G[2]); G[3] = word(rt, G[16] + 0x2Cu); if (G[3] == 0u) { G[2] = word(rt, G[16] + 0x34u); if (G[2] != 0u) { G[19] = word(rt, G[16] + 0x38u); G[18] = G[2]; put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); } G[2] = load8(G[16] + 0x30u); if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08B34C1Cu); } } G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); if (G[18] != 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 8u); G[4] = G[18]; call_here(rt, ctx, G[2]); } G[4] = G[19]; if (G[19] != 0u) { G[3] = word(rt, G[19]); G[2] = word(rt, G[3]); G[5] = G[18]; call_here(rt, ctx, G[2]); } } G[4] = G[17]; G[17] = word(rt, frame.at(0x4u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } jump(ctx, 0x08BAEF88u); } }
// 0x08BDA87C (a0 = an array of two-word elements, a1 = the index to sift from, a2 = the element count, a3 = the pair to
// place): the pair at a3 (two words plus the low byte of t0) is copied to the frame, then each level takes the right child
// (2i+2) or its left sibling, whichever 0x08B35FD8 does not answer negative for, and copies it into the slot being vacated;
// when the right child lands exactly on the count the tail element is moved into that slot instead, and 0x08BDA784 finally
// puts the saved pair at the vacated slot (t0 = the address of the node it last read).
void func_08BDA87C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x3Cu), G[23]); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); G[23] = G[5]; G[2] = G[23] << 1; G[22] = G[6]; G[20] = G[4]; G[17] = G[2] + 2u; G[3] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[6] = G[23]; G[5] = word(rt, G[7] + 4u); G[9] = word(rt, G[7]); store8(frame.at(0x10u), G[8]); put(rt, frame.at(4u), G[5]); put(rt, frame.at(0u), G[9]); if (G[3] != 0u) { G[21] = G[23]; do { G[2] = G[17] << 3; G[16] = G[20] + G[2]; G[18] = word(rt, G[16]); G[5] = word(rt, G[16] - 8u); G[19] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08B35FD8u); G[3] = G[21] << 3; G[5] = G[3] + G[20]; if (static_cast<std::int32_t>(G[2]) < 0) { G[19] = G[17] - 1u; G[2] = G[19] << 3; G[16] = G[20] + G[2]; G[18] = word(rt, G[16]); } G[2] = word(rt, G[16] + 4u); G[3] = G[19] << 1; G[17] = G[3] + 2u; G[4] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[22]) ? 1u : 0u; put(rt, G[5] + 4u, G[2]); G[21] = G[19]; put(rt, G[5], G[18]); } while (G[4] != 0u); G[6] = G[19]; } G[4] = G[20]; if (G[22] == G[17]) { G[2] = G[22] << 3; G[2] += G[20]; G[4] = word(rt, G[2] - 4u); G[5] = word(rt, G[2] - 8u); G[3] = G[6] << 3; G[3] += G[20]; put(rt, G[3] + 4u, G[4]); G[6] = G[22] - 1u; put(rt, G[3], G[5]); G[4] = G[20]; } G[5] = G[6]; G[8] = G[16]; G[6] = G[23]; G[7] = frame.at(0u); call_here(rt, ctx, 0x08BDA784u); G[23] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[20] = word(rt, frame.at(0x30u)); G[17] = word(rt, frame.at(0x24u)); G[21] = word(rt, frame.at(0x34u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_292
} // namespace gt::game

#define HOT292(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_292::name, gt::ReturnKind::kind)
HOT292(0x08ACA754u, func_08ACA754, Word);
HOT292(0x08B279BCu, func_08B279BC, Word);
HOT292(0x08B31E80u, func_08B31E80, Word);
HOT292(0x08B72314u, func_08B72314, Word);
// HOT292(0x08BD6274u, func_08BD6274, Word);  // no comparable synthetic case yet
// HOT292(0x08BD64D4u, func_08BD64D4, Word);  // no comparable synthetic case yet
HOT292(0x08BDA87Cu, func_08BDA87C, Word);
