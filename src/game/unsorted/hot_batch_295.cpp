// Hot batch 295: seventy-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (a triple search, weight scatter, constructors, buffer growth, a tree copy and teardown).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_295 {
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

// func_08AFC230 (a0 = n, a1 = a value passed on, a2 = p, a3 = q): a triple search over i < j < k < n. The indices equal to q are skipped and
// those equal to p are skipped too (a j equal to p also moves on past it); each triple goes to func_08AFBFEC with (a1, p, i, j, k, q) and the
// first accepted triple answers 1, otherwise 0.
void func_08AFC230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{23u, 0x2Cu}, {19u, 0x1Cu}, {18u, 0x18u}, {30u, 0x30u}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {17u, 0x14u}, {16u, 0x10u}});
    const s32 count = static_cast<s32>(ctx.gpr[4]);
    const u32 test_arg = ctx.gpr[5];
    const s32 p = static_cast<s32>(ctx.gpr[6]);
    const s32 q = static_cast<s32>(ctx.gpr[7]);
    put(rt, frame.at(0x0u), test_arg);
    for (s32 i = 0; i < count;) {
        if (i == q) {
            ++i;
            continue;
        }
        const s32 next = i + 1;
        if (i == p || !(next < count)) {
            i = next;
            continue;
        }
        for (s32 j = next; j < count;) {
            if (j == q) {
                ++j;
                continue;
            }
            const s32 after = j + 1;
            if (j == p || !(after < count)) {
                j = after;
                continue;
            }
            for (s32 k = after; k != count; ++k) {
                if (k == q || k == p) continue;
                const u32 hit = call_set(rt, ctx, 0x08AFBFECu, {test_arg, static_cast<u32>(p), static_cast<u32>(i), static_cast<u32>(j), static_cast<u32>(k), static_cast<u32>(q)});
                if (hit != 0u) {
                    ctx.gpr[2] = 1u;
                    return;
                }
            }
            j = after;
        }
        i = next;
    }
    ctx.gpr[2] = 0u;
}
// func_08B058A0 (a0 = self, a1 = other, f12 = scale): fills two tables of self. First, for each 4-byte entry of the list at self[0x24] (self[0x34]
// entries of two halfwords), func_08AFEC54(base, record, record + 0xC) runs with f12 = scale, where base = other's word + 240 x the entry's first
// halfword and record walks self[0x0C] in steps of 0x18; the record's halfword 0xE4 of base is set to -1 after each call. Then, for each of self[0x38]
// rows of 4 bytes from self[0x18] (halfword weight, halfword count), `count` floats from self[0] (stride 0x70) are copied to other's word + 84 x weight
// + 0x34, four bytes apart. v0 is the row count x 4 when there are no rows, 84 x weight of the last row when its count is not positive, else 0;
// v1 and f0 are the last values the asm leaves in them.
void func_08B058A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {52u, 0x20u}, {22u, 0x18u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    u32 cursor = word(rt, self + 0x24u);
    const u32 cursor_end = cursor + 2u * word(rt, self + 0x34u);
    u32 record = word(rt, self + 0x0Cu);
    while (cursor != cursor_end) {
        const u32 index = signed_half(rt, cursor);
        const u32 base = word(rt, other) + (index << 8) - (index << 4);
        cursor += 2u;
        ctx.gpr[4] = base;
        ctx.gpr[5] = record;
        ctx.gpr[6] = record + 0xCu;
        ctx.fpr[12] = scale;
        const GuestResult result = call_guest(rt, ctx, 0x08AFEC54u, {base, record, record + 0xCu}, {scale});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
        record += 0x18u;
        store16(base + 0xE4u, 0xFFFFFFFFu);
    }
    u32 row = word(rt, self + 0x18u);
    const u32 rows_end = row + (word(rt, self + 0x38u) << 2);
    u32 source = word(rt, self);
    u32 v0_value = word(rt, self + 0x38u) << 2;
    while (row != rows_end) {
        const u32 weight = signed_half(rt, row);
        u32 out = word(rt, other + 0x60u) + weight * 84u + 0x34u;
        ctx.gpr[3] = weight * 12u;
        v0_value = weight * 84u;
        if (static_cast<s32>(signed_half(rt, row + 2u)) > 0) {
            s32 k = 0;
            do {
                const float value = float_at(rt, source + 0x60u);
                ctx.fpr[0] = value;
                source += 0x70u;
                ++k;
                ctx.gpr[3] = static_cast<u32>(k);
                put_float(rt, out, value);
                out += 4u;
            } while (k < static_cast<s32>(signed_half(rt, row + 2u)));
            v0_value = 0u;
        }
        row += 4u;
    }
    ctx.gpr[2] = v0_value;
}
// func_08B11BF0 (a0 = self, a1, a2, a3 passed on): initialises the object at self. It runs func_08B11830 with the arguments as they came in and
// then func_08B0D800(self + 0xA0), sets the two vtable words, the fields at 0x1AC, 0x1B0, 0x1B4, 0x230-0x27C, 0x2D0, 0x4D4, 0x10, then calls
// func_08B28DCC for +0x1B8 and +0x1E0, func_08B2BD24 for +0x280, func_08B2EDD4 for +0x4D8, func_08B7C830 for +0xAC (a2 = 0x80), func_08B36018
// for +0x12C (a2 = 0x80) and tail-calls func_08B36018(self + 0x2D4, 0, 0x200).
void func_08B11BF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    const u32 minus_one = 0xFFFFFFFFu;
    call_here(rt, ctx, 0x08B11830u);
    call_set(rt, ctx, 0x08B0D800u, {self + 0xA0u});
    put(rt, self, 0x08CD7D60u);
    put(rt, self + 0xA0u, 0x08CD7E40u);
    put(rt, self + 0x1ACu, arg2);
    put(rt, self + 0x1B4u, minus_one);
    put(rt, self + 0x1B0u, 0u);
    call_set(rt, ctx, 0x08B28DCCu, {self + 0x1B8u});
    call_set(rt, ctx, 0x08B28DCCu, {self + 0x1E0u});
    put(rt, self + 0x260u, minus_one);
    put(rt, self + 0x238u, minus_one);
    put(rt, self + 0x25Cu, minus_one);
    for (const u32 offset : {0x230u, 0x234u, 0x23Cu, 0x240u, 0x244u, 0x248u, 0x24Cu, 0x250u, 0x254u}) put(rt, self + offset, 0u);
    store8(self + 0x258u, 0u);
    for (const u32 offset : {0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x278u}) put(rt, self + offset, 0u);
    store8(self + 0x27Cu, 0u);
    call_set(rt, ctx, 0x08B2BD24u, {self + 0x280u});
    put(rt, self + 0x2D0u, 0u);
    put(rt, self + 0x4D4u, 0u);
    call_set(rt, ctx, 0x08B2EDD4u, {self + 0x4D8u, 0x08CB4B44u});
    put(rt, self + 0x10u, arg3);
    call_set(rt, ctx, 0x08B7C830u, {self + 0xACu, arg1, 0x80u});
    call_set(rt, ctx, 0x08B36018u, {self + 0x12Cu, 0u, 0x80u});
    tail_call(ctx, 0x08B36018u, {self + 0x2D4u, 0u, 0x200u});
}
void func_08B396D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); G[17] = G[4]; G[18] = G[5]; G[16] = G[6]; call_here(rt, ctx, 0x08B3A1C4u); G[2] = word(rt, G[17] + 4u); if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = 1u; if (G[3] == G[2]) { G[4] = G[18]; call_here(rt, ctx, 0x08B39148u); G[19] = frame.at(8u); put(rt, G[16], G[2]); G[5] = G[18]; G[6] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08B396D4u); G[2] = word(rt, frame.at(0xCu)); if (G[2] != 0u) { G[4] = 0x24u; call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[5] = 2u; G[6] = G[17]; G[7] = G[19]; G[16] = G[2]; call_here(rt, ctx, 0x08B38C78u); G[2] = 0x08CDA8F8u; put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[16]); if (G[16] != 0u) { G[2] = word(rt, G[16] + 4u); G[2] += 1u; put(rt, G[16] + 4u, G[2]); } G[2] = 0x08CDA908u; put(rt, frame.at(0u), G[2]); if (G[17] != frame.at(0u)) { G[4] = word(rt, G[17] + 4u); G[3] = word(rt, frame.at(4u)); if (G[4] != 0u) { G[2] = word(rt, G[4] + 4u); G[2] -= 1u; put(rt, G[4] + 4u, G[2]); if (G[2] == 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[3] = word(rt, frame.at(4u)); } put(rt, G[17] + 4u, G[3]); if (G[3] != 0u) { G[2] = word(rt, G[3] + 4u); G[2] += 1u; put(rt, G[3] + 4u, G[2]); } } G[4] = frame.at(0u); call_here(rt, ctx, 0x08C50CCCu); } G[4] = G[19]; call_here(rt, ctx, 0x08C50CCCu); } } G[2] = G[17]; G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); }  } }
// 0x08B77524 (a0 = a code, a1 = a value, a2 = a fifth word): the code goes through its own selector first (1 -> 0x08C7A918, 2 -> 0x08C7A920, 0 ->
// 0x08C7A910, anything else stays) and a negative one answers -9. The translated code goes through the same three calls, and its value with 0x08C7A880
// (value, a1 as its calls leave it, a1's incoming device value, that value's sign extension, the incoming a2) is the answer.
void func_08B77524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {16u, 0x0u}, {31u, 0xCu}, {17u, 0x4u}});
    const u32 incoming = ctx.gpr[5], fifth = ctx.gpr[6];
    ctx.gpr[18] = incoming;
    ctx.gpr[16] = fifth;
    u32 code = ctx.gpr[4];
    if (code == 0x1u) {
        code = call_set(rt, ctx, 0x08C7A918u, {code, ctx.gpr[5]});
    } else if (static_cast<s32>(code) < 2) {
        ctx.gpr[5] = 0x2u;
        if (code == 0u) code = call_set(rt, ctx, 0x08C7A910u, {code, 0x2u});
    } else {
        ctx.gpr[5] = 0x2u;
        if (code == 0x2u) code = call_set(rt, ctx, 0x08C7A920u, {code, 0x2u});
    }
    if (static_cast<s32>(code) < 0) {
        ctx.gpr[2] = 0xFFFFFFF7u;
        return;
    }
    ctx.gpr[17] = ctx.gpr[16];
    u32 value;
    if (code == 0x1u) {
        value = call_set(rt, ctx, 0x08C7A918u, {code, ctx.gpr[5]});
    } else if (static_cast<s32>(code) < 2) {
        value = code == 0u ? call_set(rt, ctx, 0x08C7A910u, {code, ctx.gpr[5]}) : code;
    } else if (code == 0x2u) {
        value = call_set(rt, ctx, 0x08C7A920u, {code, ctx.gpr[5]});
    } else {
        value = code;
    }
    ctx.gpr[2] = call_set(rt, ctx, 0x08C7A880u, {value, ctx.gpr[5], ctx.gpr[18], sra(ctx.gpr[18], 31u), ctx.gpr[17]});
}
// func_08B7EE5C (a0 = self): sizes the buffer of self's list. When self[0x30] is not the inline buffer (self + 0x40) the list moves to a new buffer
// of 2 x count bytes (count = self[0x34]): func_08B796C4 gives the base, func_08B35EB8 allocates, func_08B79A88 copies count bytes to buffer + count,
// and self gets the new buffer, its start and its size. Otherwise a 0x400-byte buffer comes from func_08B35DAC and the three bytes at self + 0x40..0x42
// are copied to its 0x3FD..0x3FF, last first. Answers 0, or -1 when the allocation fails.
void func_08B7EE5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0xCu}, {20u, 0x10u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    if (word(rt, self + 0x30u) != self + 0x40u) {
        const u32 count = word(rt, self + 0x34u);
        const u32 first = call_set(rt, ctx, 0x08B796C4u, {self});
        const u32 buffer = call_set(rt, ctx, 0x08B35EB8u, {first, word(rt, self + 0x30u), count * 2u});
        if (buffer == 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;
            return;
        }
        call_set(rt, ctx, 0x08B79A88u, {buffer + count, buffer, count});
        put(rt, self + 0x34u, count * 2u);
        put(rt, self, buffer + count);
        put(rt, self + 0x30u, buffer);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 first = call_set(rt, ctx, 0x08B796C4u, {self});
    const u32 buffer = call_set(rt, ctx, 0x08B35DACu, {first, 0x400u});
    if (buffer == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    put(rt, self + 0x34u, 0x400u);
    put(rt, self + 0x30u, buffer);
    for (s32 k = 2; k != -1; --k) store8(buffer + 0x3FDu + static_cast<u32>(k), load8(self + 0x40u + static_cast<u32>(k)));
    put(rt, self, buffer + 0x3FDu);
    ctx.gpr[2] = 0u;
}
void func_08BA8C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CC1918u; G[17] = G[4] + 0x28u; G[18] = G[4]; put(rt, G[4], G[2]); if (G[17] != 0u) { G[16] = G[4] + 0x4Cu; if (G[16] != G[17]) { G[19] = frame.at(1u); G[16] -= 0xCu; while (true) { G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = G[19]; call_here(rt, ctx, 0x08BA76B8u); G[2] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[16] == G[17]) break; G[16] -= 0xCu; } } } G[16] = word(rt, G[18] + 0x1Cu); G[2] = 0x08CC18E0u; put(rt, G[18], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[4] = word(rt, G[18] + 8u); G[5] = word(rt, G[18] + 0xCu); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8E5D8u); G[4] = word(rt, G[18] + 8u); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CBF518u; put(rt, G[18], G[2]); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C2605C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x8u), G[18]); G[20] = G[4]; G[16] = G[5]; G[17] = G[6]; G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[19] = G[2]; G[4] = G[2] + 0x10u; G[5] = G[16] + 0x10u; if (G[4] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[4] = G[19] + 0x14u; G[5] = G[16] + 0x14u; call_here(rt, ctx, 0x08A76ABCu); } put(rt, G[19] + 0xCu, 0u); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 0xCu); put(rt, G[19] + 4u, G[17]); put(rt, G[19], G[2]); put(rt, G[19] + 8u, 0u); if (G[5] != 0u) { G[4] = G[20]; G[6] = G[19]; call_here(rt, ctx, 0x08C2605Cu); put(rt, G[19] + 0xCu, G[2]); } G[17] = word(rt, G[16] + 8u); G[18] = G[19]; while (G[17] != 0u) { G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[4] = G[2] + 0x10u; G[5] = G[17] + 0x10u; if (G[4] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x14u; call_here(rt, ctx, 0x08A76ABCu); } put(rt, G[16] + 0xCu, 0u); G[4] = G[20]; G[6] = G[16]; G[2] = word(rt, G[17]); G[3] = word(rt, G[17] + 0xCu); put(rt, G[16] + 4u, G[18]); G[5] = G[3]; put(rt, G[16] + 8u, 0u); put(rt, G[16], G[2]); put(rt, G[18] + 8u, G[16]); G[18] = G[16]; if (G[3] != 0u) { call_here(rt, ctx, 0x08C2605Cu); put(rt, G[16] + 0xCu, G[2]); } G[2] = word(rt, G[17] + 8u); G[17] = G[2]; } G[2] = G[19]; G[20] = word(rt, frame.at(0x10u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_295
} // namespace gt::game

#define HOT295(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_295::name, gt::ReturnKind::kind)
HOT295(0x08AFC230u, func_08AFC230, Word);
HOT295(0x08B058A0u, func_08B058A0, Word);
HOT295(0x08B11BF0u, func_08B11BF0, Word);
HOT295(0x08B396D4u, func_08B396D4, Word);
HOT295(0x08B77524u, func_08B77524, Word);
HOT295(0x08B7EE5Cu, func_08B7EE5C, Word);
// HOT295(0x08BA8C48u, func_08BA8C48, Word);  // no comparable synthetic case yet
// HOT295(0x08C2605Cu, func_08C2605C, Word);  // no comparable synthetic case yet
