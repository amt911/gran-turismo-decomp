// Hot batch 273: sixty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (element copies and fills with nested vectors, a reference walk over 64-bit pairs, a string
// search over a table, a dispatch under a lock and two record constructors that pick a default callback).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_273 {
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

// 0x08B0066C(self = a0, dest = a1, index = a2, first = a3, second = t0): 0x08C45F08(first, second, index) and
// 0x08C46184(sp + 0x14, v0, v1) leave a cursor; the header at word(self + 0xD8) + (index << 9) + 0x80 reports
// ((word(header + 0x1FC) >> 8) & 0xF) records of 0x10 bytes, and each is asked of 0x08C45D84(sp) and
// 0x08C45F1C(sp + 0x14, key, previous) and handed to 0x08C46A5C(dest, ...), one 0x10-byte output record per entry;
// v0 = that count field read once more at the end. The register a2 carries the terminator of the first call's pair
// across iterations.
void func_08B0066C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x90u); put(rt, frame.at(0x78u), G[18]); G[18] = G[5]; G[5] = G[8]; put(rt, frame.at(0x74u), G[17]); G[17] = G[4]; G[4] = G[7]; put(rt, frame.at(0x84u), G[31]); put(rt, frame.at(0x80u), G[20]); G[20] = frame.at(0x14u); put(rt, frame.at(0x70u), G[16]); G[16] = G[6]; G[16] = G[16] << 9; put(rt, frame.at(0x7Cu), G[19]); call_here(rt, ctx, 0x08C45F08u); G[5] = G[2]; G[6] = G[3]; G[4] = G[20]; put(rt, frame.at(0x60u), G[2]); G[16] += 0x80u; put(rt, frame.at(0x64u), G[3]); put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(0x10u), G[3]); call_here(rt, ctx, 0x08C46184u); G[3] = word(rt, G[17] + 0xD8u); G[16] = G[3] + G[16]; G[2] = word(rt, G[16] + 0x1FCu); G[2] = (G[2] >> 8) & 0xFu; G[2] = G[2] << 4; G[17] = G[16] + G[2]; put(rt, frame.at(0u), G[16]); if (G[17] != G[16]) { G[19] = frame.at(4u); do { G[4] = frame.at(0u); call_here(rt, ctx, 0x08C45D84u); G[5] = G[2]; G[4] = G[20]; call_here(rt, ctx, 0x08C45F1Cu); put(rt, frame.at(4u), G[2]); G[5] = G[18] + 0x10u; G[4] = G[18]; put(rt, frame.at(8u), G[3]); G[18] = G[5]; G[6] = word(rt, G[19] + 4u); G[5] = word(rt, G[19]); put(rt, frame.at(0x60u), G[2]); put(rt, frame.at(0x64u), G[3]); call_here(rt, ctx, 0x08C46A5Cu); G[2] = word(rt, frame.at(0u)); G[2] += 0x10u; put(rt, frame.at(0u), G[2]); } while (G[17] != G[2]); } G[2] = word(rt, G[16] + 0x1FCu); G[2] = (G[2] >> 8) & 0xFu; G[20] = word(rt, frame.at(0x80u)); G[19] = word(rt, frame.at(0x7Cu)); G[18] = word(rt, frame.at(0x78u)); G[17] = word(rt, frame.at(0x74u)); G[16] = word(rt, frame.at(0x70u)); } } }
// 0x08B0E5B8(self = a0, other = a1): 0x08B34888(self + 4) first; when self is word(other + 0x58) it bumps
// word(self + 0x108), asks 0x08B1FBAC(self + 0xF8, other + 0x5C) and 0x08B1FC48(...), and when that holder's +4 is
// clear it copies word(other + 0xEC) into self + 0xEC, calls the vtable slot word(word(self) + 0x24) and keeps the
// byte at self + 0x68 (cleared before the call); 0x08B34B24(self + 4) closes, and that byte being set tail-calls
// 0x08B0DEB0(self).
void func_08B0E5B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); G[20] = G[4] + 4u; put(rt, frame.at(4u), G[17]); G[17] = G[5]; put(rt, frame.at(0u), G[16]); G[16] = G[4]; G[4] = G[20]; put(rt, frame.at(0xCu), G[19]); G[19] = G[17] + 0x5Cu; put(rt, frame.at(8u), G[18]); put(rt, frame.at(0x14u), G[31]); G[18] = G[16] + 0xF8u; call_here(rt, ctx, 0x08B34888u); G[5] = G[19]; G[2] = word(rt, G[17] + 0x58u); G[4] = G[18]; bool keep = false; if (G[16] == G[2]) { G[2] = word(rt, G[16] + 0x108u); G[2] += 1u; put(rt, G[16] + 0x108u, G[2]); call_here(rt, ctx, 0x08B1FBACu); G[5] = G[19]; G[4] = G[18]; if (G[2] != 0u) { G[2] = word(rt, G[17] + 0xECu); if (G[2] != 0u) put(rt, G[16] + 0xECu, G[2]); call_here(rt, ctx, 0x08B1FC48u); G[2] = word(rt, G[18] + 4u); G[4] = G[16]; if (G[2] == 0u) { G[3] = word(rt, G[16]); G[17] = load8(G[16] + 0x68u); store8(G[16] + 0x68u, 0u); G[2] = word(rt, G[3] + 0x24u); call_here(rt, ctx, G[2]); keep = true; } } } if (!keep) G[17] = 0u; G[4] = G[20]; call_here(rt, ctx, 0x08B34B24u); G[4] = G[16]; tail = G[17] != 0u; G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } if (tail) jump(ctx, 0x08B0DEB0u); } }
// 0x08B1EA48(self = a0, text = a1): a lookup table — self + 4 is the entry count, self + 8 the entry array (two
// words per entry) and self + 0 the object 0x08B37954(object, sp) and 0x08B1AC1C(sp + 0x10, sp) work on. Every
// entry is filled with -1 first; the scan repeats while the callee's key keeps advancing. v0 = 1 when 0x08B37954
// hits, 0 otherwise; a null text or a null object answers 0 at once.
void func_08B1EA48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {31u, 0x24u}});
    u32 result = 0u;
    if (text != 0u) {
        u32 table = word(rt, self);
        if (table != 0u) {
            u32 end = text;
            if (load8(text) != 0u) {
                end = text + 1u;
                while (load8(end) != 0u) end += 1u;
            }
            const s32 count = static_cast<s32>(word(rt, self + 4u));
            const u32 entries = word(rt, self + 8u);
            put(rt, frame.at(4u), end);
            put(rt, frame.at(0xCu), entries);
            put(rt, frame.at(0x14u), text);
            put(rt, frame.at(0u), text);
            put(rt, frame.at(8u), static_cast<u32>(count));
            put(rt, frame.at(0x10u), text);
            u32 argument = end;
            if (count > 0) {
                argument = 0xFFFFFFFFu;
                for (s32 i = 0; i < count; ++i) {
                    const u32 entry = entries + (static_cast<u32>(i) << 3);
                    put(rt, entry, 0xFFFFFFFFu);
                    put(rt, entry + 4u, 0xFFFFFFFFu);
                }
            }
            ctx.gpr[6] = argument;
            for (;;) {
                ctx.gpr[4] = table;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B37954u);
                ctx.gpr[4] = frame.at(0x10u);
                if (ctx.gpr[2] != 0u) {
                    result = 1u;
                    break;
                }
                if (word(rt, frame.at(0x10u)) == word(rt, frame.at(4u))) break;
                call_here(rt, ctx, 0x08B1AC1Cu);
                const u32 current = word(rt, frame.at(0x10u));
                if (current == word(rt, frame.at(4u))) break;
                put(rt, frame.at(0x14u), current);
                table = word(rt, self);
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x08BDF054(first = a0, last = a1, dest = a2): copies each 0x10-byte record of [first, last) onto the next
// 0x10-byte record from dest — the halfword tag, then a word vector at +4 / +8 of sra(word(+8) - word(+4), 2)
// elements, allocated with 0x08B35DA0(elements << 2) when the magic-multiply test is nonzero, and filled by
// 0x08BDEAD8(begin, end, block, sp); +0xC takes block + that byte count. v0 = the dest cursor at the end.
void func_08BDF054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); G[21] = G[5]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[6]; put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); if (G[5] != G[4]) { G[2] = 0xB6DB0000u; G[22] = 0xB6DB6DB7u; G[3] = G[4]; do { G[18] = G[3] + 4u; G[19] += 0x10u; G[17] = G[16] + 4u; if (G[16] != 0u) { G[2] = load16(G[3]); G[4] = 0u; G[20] = 0u; store16(G[16], G[2]); G[3] = word(rt, G[3] + 4u); G[2] = word(rt, G[18] + 4u); put(rt, G[16] + 4u, 0u); G[2] -= G[3]; G[2] = sra(G[2], 2); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int64_t>(static_cast<std::int32_t>(G[22])); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); put(rt, G[17] + 4u, 0u); G[3] = ctx.lo; put(rt, G[17] + 8u, 0u); if (G[3] != 0u) { G[20] = G[2] << 2; G[4] = G[20]; call_here(rt, ctx, 0x08B35DA0u); G[4] = G[2]; } put(rt, G[17] + 4u, G[4]); G[2] = G[4] + G[20]; G[6] = G[4]; put(rt, G[17], G[4]); G[7] = frame.at(0u); G[5] = word(rt, G[18] + 4u); G[4] = word(rt, G[18]); put(rt, G[17] + 8u, G[2]); call_here(rt, ctx, 0x08BDEAD8u); put(rt, G[17] + 4u, G[2]); } G[3] = G[19]; G[16] += 0x10u; } while (G[19] != G[21]); } G[2] = G[16]; G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08BDF244(first = a0, last = a1, dest = a2): the same copy as 0x08BDF054 (tag halfword, the vector at +4 / +8
// of sra(word(+8) - word(+4), 2) elements through the magic-multiply test, 0x08B35DA0 and 0x08BDEAD8, the byte count
// at +0xC); v0 = the dest cursor.
void func_08BDF244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 out = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    for (u32 source = first; source != last; source += 0x10u) {
        if (out != 0u) {
            store16(out, load16(source));
            const u32 begin = word(rt, source + 4u);
            const u32 elements = sra(word(rt, source + 8u) - begin, 2);
            put(rt, out + 4u, 0u);
            put(rt, out + 8u, 0u);
            put(rt, out + 0xCu, 0u);
            const std::int64_t product =
                static_cast<std::int64_t>(static_cast<s32>(elements)) * static_cast<std::int64_t>(static_cast<s32>(0xB6DB6DB7u));
            ctx.lo = static_cast<u32>(product);
            ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
            u32 bytes = 0u;
            u32 block = 0u;
            if (ctx.lo != 0u) {
                bytes = elements << 2;
                ctx.gpr[4] = bytes;
                call_here(rt, ctx, 0x08B35DA0u);
                block = ctx.gpr[2];
            }
            put(rt, out + 8u, block);
            put(rt, out + 4u, block);
            put(rt, out + 0xCu, block + bytes);
            ctx.gpr[4] = word(rt, source + 4u);
            ctx.gpr[5] = word(rt, source + 8u);
            ctx.gpr[6] = block;
            ctx.gpr[7] = frame.at(0u);
            call_here(rt, ctx, 0x08BDEAD8u);
            put(rt, out + 8u, ctx.gpr[2]);
        }
        out += 0x10u;
    }
    ctx.gpr[2] = out;
}
// 0x08BDF14C(dest = a0, count = a1, source = a2): the same record copy as 0x08BDF054, but `count` consecutive
// 0x10-byte records from dest all take the one record at source. No v0 is set.
void func_08BDF14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    if (count != 0u) ctx.gpr[2] = 0xB6DB0000u; // the upper half of the divisor, left when no record is built
    for (u32 i = 0; i < count; ++i) {
        if (out != 0u) {
            store16(out, load16(source));
            const u32 begin = word(rt, source + 4u);
            const u32 elements = sra(word(rt, source + 8u) - begin, 2);
            put(rt, out + 4u, 0u);
            put(rt, out + 8u, 0u);
            put(rt, out + 0xCu, 0u);
            const std::int64_t product =
                static_cast<std::int64_t>(static_cast<s32>(elements)) * static_cast<std::int64_t>(static_cast<s32>(0xB6DB6DB7u));
            ctx.lo = static_cast<u32>(product);
            ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
            u32 bytes = 0u;
            u32 block = 0u;
            if (ctx.lo != 0u) {
                bytes = elements << 2;
                ctx.gpr[4] = bytes;
                call_here(rt, ctx, 0x08B35DA0u);
                block = ctx.gpr[2];
            }
            put(rt, out + 8u, block);
            put(rt, out + 4u, block);
            put(rt, out + 0xCu, block + bytes);
            ctx.gpr[4] = word(rt, source + 4u);
            ctx.gpr[5] = word(rt, source + 8u);
            ctx.gpr[6] = block;
            ctx.gpr[7] = frame.at(0u);
            call_here(rt, ctx, 0x08BDEAD8u);
            put(rt, out + 8u, ctx.gpr[2]);
        }
        out += 0x10u;
    }
}
// 0x08BDF33C(dest = a0, count = a1, source = a2): the same fill as 0x08BDF14C — `count` 0x10-byte records from
// dest take the one record at source; no v0 is set.
void func_08BDF33C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    if (count != 0u) ctx.gpr[2] = 0xB6DB0000u; // the upper half of the divisor, left when no record is built
    for (u32 i = 0; i < count; ++i) {
        if (out != 0u) {
            store16(out, load16(source));
            const u32 begin = word(rt, source + 4u);
            const u32 elements = sra(word(rt, source + 8u) - begin, 2);
            put(rt, out + 4u, 0u);
            put(rt, out + 8u, 0u);
            put(rt, out + 0xCu, 0u);
            const std::int64_t product =
                static_cast<std::int64_t>(static_cast<s32>(elements)) * static_cast<std::int64_t>(static_cast<s32>(0xB6DB6DB7u));
            ctx.lo = static_cast<u32>(product);
            ctx.hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
            u32 bytes = 0u;
            u32 block = 0u;
            if (ctx.lo != 0u) {
                bytes = elements << 2;
                ctx.gpr[4] = bytes;
                call_here(rt, ctx, 0x08B35DA0u);
                block = ctx.gpr[2];
            }
            put(rt, out + 8u, block);
            put(rt, out + 4u, block);
            put(rt, out + 0xCu, block + bytes);
            ctx.gpr[4] = word(rt, source + 4u);
            ctx.gpr[5] = word(rt, source + 8u);
            ctx.gpr[6] = block;
            ctx.gpr[7] = frame.at(0u);
            call_here(rt, ctx, 0x08BDEAD8u);
            put(rt, out + 8u, ctx.gpr[2]);
        }
        out += 0x10u;
    }
}
// 0x08BE7730(first = a0, last = a1, source = a2): copies the record at source onto every 0x60-byte record of
// [first, last) — the words at +4 / +8, the five floats at +0xC..+0x1C, then the two sub-objects at +0x20 and +0x40
// (each through 0x089641C4(record + 0x20, source + 0x20) when the two differ, plus the word at +0x30 / +0x50).
// v0 = word(source + 4) as the loop leaves it, untouched when the range is empty.
void func_08BE7730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); auto &F = ctx.fpr; put(rt, frame.at(0x1Cu), G[23]); G[23] = G[5]; put(rt, frame.at(4u), G[17]); G[17] = G[6]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0u), G[16]); if (G[4] != G[5]) { G[16] = G[4]; G[20] = G[4]; G[22] = G[6] + 0x20u; G[21] = G[6] + 0x40u; G[2] = word(rt, G[17] + 4u); while (true) { G[3] = word(rt, G[17] + 8u); F[0] = float_at(rt, G[17] + 0xCu); F[1] = float_at(rt, G[17] + 0x10u); F[2] = float_at(rt, G[17] + 0x14u); F[3] = float_at(rt, G[17] + 0x18u); F[4] = float_at(rt, G[17] + 0x1Cu); G[18] = G[16] + 0x20u; G[20] += 0x60u; G[19] = G[16] + 0x40u; put(rt, G[16] + 4u, G[2]); G[5] = G[22]; G[4] = G[18]; put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, F[0]); put_float(rt, G[16] + 0x10u, F[1]); put_float(rt, G[16] + 0x14u, F[2]); put_float(rt, G[16] + 0x18u, F[3]); put_float(rt, G[16] + 0x1Cu, F[4]); G[16] = G[20]; if (G[18] != G[22]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[22] + 0x10u); put(rt, G[18] + 0x10u, G[3]); } G[4] = G[19]; G[5] = G[21]; if (G[19] != G[21]) { call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[21] + 0x10u); put(rt, G[19] + 0x10u, G[3]); } if (G[20] == G[23]) break; G[2] = word(rt, G[17] + 4u); } } G[23] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08C28418(self = a0, owner = a1, range = a2, pair = a3): 0x08A5BC20(0x24, 4) makes a 0x24-byte object and
// 0x08A80214(object, owner) prepares it; the vtable 0x08CD4180 goes to +0, the range's words to +0x14 / +0x18 (the
// +0x18 half cleared when the range's first word is 0x08B867AC and its second is 0) and the pair's words to
// +0x1C / +0x20. Then 0x08A5D414(sp + 4, sp, range_first, a3), 0x08A7C5C8(self, sp + 4) and 0x08A5B9EC(sp + 4).
void func_08C28418(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 first = word(rt, ctx.gpr[6]);
    const u32 second = word(rt, ctx.gpr[6] + 4u);
    const u32 third = word(rt, ctx.gpr[7]);
    const u32 fourth = word(rt, ctx.gpr[7] + 4u);
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {31u, 0x30u}});
    ctx.gpr[4] = 0x24u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    ctx.gpr[5] = owner;
    call_here(rt, ctx, 0x08A80214u);
    put(rt, object, 0x08CD4180u);
    u32 payload = second;
    u32 tag = first;
    if (first == 0x08B867ACu && second == 0u) {
        tag = 0x08B867ACu;
        payload = 0u;
    }
    put(rt, object + 0x18u, payload);
    put(rt, object + 0x14u, tag);
    put(rt, object + 0x20u, fourth);
    put(rt, object + 0x1Cu, third);
    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[6] = first;
    put(rt, frame.at(0u), object);
    call_here(rt, ctx, 0x08A5D414u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, 0x08A7C5C8u);
    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08C2A444(self = a0, owner = a1, range = a2, pair = a3): the same build as 0x08C28418 with the vtable
// 0x08CD4300 — 0x08A5BC20(0x24, 4) and 0x08A80214(object, owner), the range's words at +0x14 / +0x18 (the +0x18
// half cleared for the 0x08B867AC/0 pair), the pair's at +0x1C / +0x20, then 0x08A5D414(sp + 4, sp, range_first, a3),
// 0x08A7C5C8(self, sp + 4) and 0x08A5B9EC(sp + 4).
void func_08C2A444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); G[23] = G[4]; G[4] = 0x24u; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[16] = G[5]; G[5] = 4u; put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[19] = word(rt, G[6] + 4u); G[18] = word(rt, G[6]); G[22] = word(rt, G[7]); G[21] = word(rt, G[7] + 4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08A80214u); G[7] = 0x08B80000u; G[2] = 0x08CD4300u; G[3] = 0x08B867ACu; put(rt, G[17], G[2]); G[4] = G[20]; G[5] = frame.at(0u); G[6] = G[18]; G[2] = G[19]; if (G[18] == G[3]) { if (G[19] == 0u || G[18] == 0u) { G[6] = 0x08B867ACu; G[2] = 0u; } } put(rt, G[17] + 0x18u, G[2]); put(rt, G[17] + 0x14u, G[6]); put(rt, G[17] + 0x20u, G[21]); put(rt, G[17] + 0x1Cu, G[22]); put(rt, frame.at(0u), G[17]); call_here(rt, ctx, 0x08A5D414u); G[4] = G[23]; G[5] = G[20]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_273
} // namespace gt::game

#define HOT273(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_273::name, gt::ReturnKind::kind)
// HOT273(0x08B0066Cu, func_08B0066C, Word);  // no comparable synthetic case yet
// HOT273(0x08B0E5B8u, func_08B0E5B8, Word);  // no comparable synthetic case yet
HOT273(0x08B1EA48u, func_08B1EA48, Word);
HOT273(0x08BDF054u, func_08BDF054, Word);
HOT273(0x08BDF244u, func_08BDF244, Word);
HOT273(0x08BDF14Cu, func_08BDF14C, Word);
HOT273(0x08BDF33Cu, func_08BDF33C, Word);
HOT273(0x08BE7730u, func_08BE7730, Word);
HOT273(0x08C28418u, func_08C28418, Word);
// HOT273(0x08C2A444u, func_08C2A444, Word);  // no comparable synthetic case yet
