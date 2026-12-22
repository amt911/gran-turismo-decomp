// Hot batch 289: seventy-four and seventy-five-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a sorted bucket insert, slot claims, list erasure and a table of child updates).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_289 {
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

// Calls vtable slot 0xA0 of the object, then func_08B17A98 on its result. Calls vtable slot 0xA8 of the object with a 0x40-byte
// scratch block, copies that block through the frame and then the table at a1+0xA8, and finally calls func_08B17AA8.
void func_08B16DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    put(rt, frame.at(0x90u), G[31]);
    put(rt, frame.at(0x8Cu), G[19]);
    put(rt, frame.at(0x88u), G[18]);
    put(rt, frame.at(0x84u), G[17]);
    put(rt, frame.at(0x80u), G[16]);

    const u32 self = G[4];
    const u32 other = G[5];
    const u32 scratch = frame.at(0x40u);
    const u32 stack = frame.at(0u);
    G[18] = other;
    G[17] = scratch;
    G[16] = self;

    G[4] = self;
    G[3] = word(rt, self);
    G[2] = word(rt, G[3] + 0xA0u);
    call_here(rt, ctx, G[2]);
    const u32 owner = G[2];
    G[4] = owner;
    G[19] = owner;
    call_here(rt, ctx, 0x08B17A98u);
    const u32 value = G[2];

    G[3] = word(rt, self);
    G[9] = (word(rt, other + 0x7Cu) ^ 3u) == 0u ? 1u : 0u;
    G[8] = word(rt, other + 0x9Cu);
    G[7] = word(rt, other + 0x98u);
    G[10] = word(rt, G[3] + 0xA8u);
    G[6] = value;
    G[5] = self;
    G[4] = scratch;
    call_here(rt, ctx, G[10]);

    const auto copy_words = [&rt](u32 src, u32 dst, unsigned count) {
        for (unsigned i = 0; i < count; ++i) put(rt, dst + 4u * i, word(rt, src + 4u * i));
    };
    // Scratch 0x40.. to the stack at 0.., four words per step up to 0x70, then the three words at 0x70.
    u32 from = scratch;
    u32 to = stack;
    for (; from != frame.at(0x70u); from += 0x10u, to += 0x10u) copy_words(from, to, 4u);
    copy_words(from, to, 3u);
    G[17] = from;
    G[8] = to;
    G[9] = frame.at(0x30u);

    // The stack block at 0.. to the table at other+0xA8, the same way.
    u32 dst = other + 0xA8u;
    G[6] = dst;
    from = stack;
    for (; from != frame.at(0x30u); from += 0x10u, dst += 0x10u) copy_words(from, dst, 4u);
    copy_words(from, dst, 3u);
    G[7] = from;
    G[5] = word(rt, from + 4u);
    G[4] = owner;
    G[6] = dst;
    call_here(rt, ctx, 0x08B17AA8u);

    G[19] = word(rt, frame.at(0x8Cu));
    G[18] = word(rt, frame.at(0x88u));
    G[17] = word(rt, frame.at(0x84u));
    G[16] = word(rt, frame.at(0x80u));
}
void func_08B2C504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[18] = G[4]; G[17] = G[5]; G[2] = word(rt, G[5] + 4u); G[16] = G[2] - G[5]; G[5] = G[16]; call_here(rt, ctx, 0x08B2C4A4u); G[8] = G[2] << 2; G[9] = G[2]; G[2] = G[8] + G[18]; G[4] = word(rt, G[2] + 0x10u); G[7] = 0u; bool head = true; if (G[4] != 0u) { G[3] = word(rt, G[4] + 4u); G[6] = G[4]; G[5] = G[3] - G[4]; G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[2] != 0u) G[2] = G[8] + G[18]; else { while (true) { G[2] = G[17] < G[4] ? 1u : 0u; if (G[16] == G[5] && G[2] != 0u) { if (G[7] != 0u) head = false; else G[2] = G[8] + G[18]; break; } G[4] = word(rt, G[4] + 0xCu); G[7] = G[6]; head = false; if (G[4] == 0u) break; G[2] = word(rt, G[4] + 4u); G[5] = G[2] - G[4]; G[3] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[3] != 0u) break; head = true; G[6] = G[4]; } } } if (head) put(rt, G[2] + 0x10u, G[17]); else put(rt, G[7] + 0xCu, G[17]); put(rt, G[17] + 8u, G[7]); put(rt, G[17] + 0xCu, G[4]); if (G[4] != 0u) put(rt, G[4] + 8u, G[17]); else { G[3] = G[18]; G[4] = 0xFu; G[5] = 0xFFFFFFFFu; while (true) { G[2] = word(rt, G[3] + 0x4Cu); G[3] -= 4u; if (G[2] != 0u) { if (G[9] == G[4]) put(rt, G[18] + 0x50u, G[17]); break; } G[4] -= 1u; if (G[4] == G[5]) break; } } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// Claims a free 0x418-byte slot of the table at self+0x12B0 (32 slots; slot k's flag is the word at self+0x16C0+0x418k).
// Callers pass G[9] < 0x401 (signed); otherwise nothing happens. Returns 1 when a slot was claimed, else 0.
void func_08B30538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[30]);
    put(rt, frame.at(0x18u), G[22]);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x1Cu), G[23]);
    put(rt, frame.at(0x4u), G[17]);

    const u32 self = G[4];
    const bool small = static_cast<std::int32_t>(G[9]) < 0x401;
    G[2] = small ? 1u : 0u;
    G[30] = G[10];
    G[22] = G[8];
    G[21] = G[7];
    G[20] = G[6];
    G[19] = G[9];
    G[16] = self;
    G[18] = 0u;
    u32 claimed = 0u;

    if (small) {
        G[23] = self + 0x8FCu;
        G[4] = G[23];
        call_here(rt, ctx, 0x08B344E0u);

        u32 slot = self + 0x12B0u;
        u32 claim = self + 0x12B8u;
        u32 probe = self + 0x16C0u;
        u32 count = 0u;
        bool found = false;
        for (;;) {
            const u32 flag = word(rt, probe);
            count += 1u;
            probe += 0x418u;
            if (flag == 0u) {
                found = true;
                break;
            }
            slot += 0x418u;
            claim += 0x418u;
            if (count == 0x20u) break;
        }

        if (found) {
            G[16] = slot + 0x10u;
            G[3] = 0u;
            G[2] = 0u;
            put(rt, slot + 0xCu, G[3]);
            G[4] = G[16];
            G[5] = 0u;
            put(rt, slot + 8u, G[2]);
            G[6] = 0x400u;
            call_here(rt, ctx, 0x08B36018u);
            put(rt, slot + 8u, G[20]);
            G[4] = G[16];
            G[5] = G[22];
            put(rt, slot + 0xCu, G[21]);
            G[6] = G[19];
            claimed = 1u;
            put(rt, claim + 0x408u, 0u);
            put(rt, claim + 0x40Cu, 0u);
            put(rt, claim + 0x410u, 0u);
            call_here(rt, ctx, 0x08B79A88u);
            put(rt, claim + 0x40Cu, G[30]);
            put(rt, claim + 0x408u, G[19]);
        } else {
            G[5] = 0x20u;
        }
        G[4] = G[23];
        call_here(rt, ctx, 0x08B3457Cu);
    }

    G[2] = claimed;
    G[30] = word(rt, frame.at(0x20u));
    G[22] = word(rt, frame.at(0x18u));
    G[21] = word(rt, frame.at(0x14u));
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(0x8u));
    G[16] = word(rt, frame.at(0x0u));
    G[23] = word(rt, frame.at(0x1Cu));
    G[17] = word(rt, frame.at(0x4u));
}
// Reference-counted pointer assignment: out (G4) becomes a new object (vtable 0x08CDA8F8 / 0x08CDA908 in its first word,
// its count at +4 incremented). The previous referent, if any, is released (count at +4 decremented; at zero its vtable
// slot +4 runs). Returns out.
void func_08B395AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x28u), G[31]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x10u), G[16]);

    const auto add_ref = [&rt](u32 obj) { put(rt, obj + 4u, word(rt, obj + 4u) + 1u); };

    const u32 out = G[4];
    const u32 holder = G[6];
    const u32 source = G[7];
    G[21] = 0x08CDA8F8u;
    G[19] = holder;
    G[18] = source;
    G[17] = out;
    G[3] = word(rt, holder + 4u);
    put(rt, out, G[21]);
    put(rt, out + 4u, G[3]);
    if (G[3] != 0u) add_ref(G[3]);

    G[3] = word(rt, source + 4u);
    G[20] = 0x08CDA908u;
    put(rt, out, G[20]);
    if (G[3] != 0u) {
        G[3] = load16(G[3] + 8u);
        if (G[3] != 5u) {
            G[4] = 0x24u;
            call_here(rt, ctx, 0x08B62344u);
            const u32 fresh = G[2];
            G[16] = fresh;
            G[4] = fresh;
            G[6] = G[19];
            G[7] = G[18];
            G[5] = 1u;
            call_here(rt, ctx, 0x08B38C78u);
            put(rt, frame.at(0u), G[21]);
            put(rt, frame.at(4u), G[16]);
            if (G[16] != 0u) add_ref(G[16]);
            put(rt, frame.at(0u), G[20]);

            if (out != frame.at(0u)) {
                G[4] = word(rt, out + 4u);
                G[3] = word(rt, frame.at(4u));
                if (G[4] != 0u) {
                    G[2] = word(rt, G[4] + 4u) - 1u;
                    put(rt, G[4] + 4u, G[2]);
                    if (G[2] == 0u) {
                        G[3] = word(rt, G[4]);
                        G[2] = word(rt, G[3] + 4u);
                        call_here(rt, ctx, G[2]);
                    }
                    G[3] = word(rt, frame.at(4u));
                }
                put(rt, out + 4u, G[3]);
                if (G[3] != 0u) add_ref(G[3]);
            }
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08C50CCCu);
        }
    }

    G[2] = out;
    G[21] = word(rt, frame.at(0x24u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[20] = word(rt, frame.at(0x20u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_08C11A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { auto &F = ctx.fpr; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); G[2] = 0xAAAAAAABu; G[16] = G[4]; G[10] = word(rt, G[4]); G[8] = word(rt, G[4] + 4u); G[7] = word(rt, G[4] + 8u); G[3] = G[5] - G[10]; G[3] = sra(G[3], 5); const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); G[2] = G[6]; G[17] = ctx.lo; bool grow = G[8] == G[7]; if (!grow) { G[19] = G[8] + 0x20u; grow = G[8] != G[5]; } if (grow) { call_here(rt, ctx, 0x08C11600u); G[10] = word(rt, G[16]); } else { G[18] = G[6] + 0x20u; G[4] = G[19]; G[5] = G[18]; G[21] = G[8] + 0x40u; G[20] = G[6] + 0x40u; if (G[8] != 0u) { G[3] = word(rt, G[6] + 4u); F[0] = float_at(rt, G[2] + 0xCu); F[1] = float_at(rt, G[2] + 0x10u); F[2] = float_at(rt, G[2] + 0x14u); F[3] = float_at(rt, G[2] + 0x18u); F[4] = float_at(rt, G[2] + 0x1Cu); G[6] = word(rt, G[6] + 8u); G[2] = 0x08CCFF88u; put(rt, G[8], G[2]); put(rt, G[8] + 4u, G[3]); put(rt, G[8] + 8u, G[6]); put_float(rt, G[8] + 0xCu, F[0]); put_float(rt, G[8] + 0x10u, F[1]); put_float(rt, G[8] + 0x14u, F[2]); put_float(rt, G[8] + 0x18u, F[3]); put_float(rt, G[8] + 0x1Cu, F[4]); call_here(rt, ctx, 0x0896418Cu); G[4] = G[21]; G[2] = word(rt, G[18] + 0x10u); G[5] = G[20]; put(rt, G[19] + 0x10u, G[2]); call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[20] + 0x10u); put(rt, G[21] + 0x10u, G[2]); } G[8] = word(rt, G[16] + 4u); G[10] = word(rt, G[16]); G[2] = G[8] + 0x60u; put(rt, G[16] + 4u, G[2]); } G[2] = G[17] << 7; G[3] = G[17] << 5; G[2] -= G[3]; G[2] = G[10] + G[2]; G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); }  } } }
void func_08C1C304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[19] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[18] = G[5]; bool all = false; if (G[2] == G[5]) { G[22] = G[4] + 4u; all = G[6] == G[22]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B87AB0u); put(rt, G[19] + 0x10u, G[22]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[22]); put(rt, G[19] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[21] != G[5]) { G[23] = 0x08D74FD0u; G[20] = G[5]; G[22] = G[19] + 4u; do { G[4] = G[18]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[20]; G[5] = G[22]; G[18] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[16] + 0x10u); G[5] = 0xFFFFFFFFu; G[20] = G[18]; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[23]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[21] != G[18]); } } G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C1C4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[6]; G[19] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[18] = G[5]; bool all = false; if (G[2] == G[5]) { G[22] = G[4] + 4u; all = G[6] == G[22]; } if (all) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B87B60u); put(rt, G[19] + 0x10u, G[22]); put(rt, G[19] + 0x14u, 0u); put(rt, G[19] + 0xCu, G[22]); put(rt, G[19] + 8u, 0u); } else { G[2] = 0x08D70000u; if (G[21] != G[5]) { G[23] = 0x08D74FD0u; G[20] = G[5]; G[22] = G[19] + 4u; do { G[4] = G[18]; call_here(rt, ctx, 0x08B5F100u); G[4] = G[20]; G[5] = G[22]; G[18] = G[2]; call_here(rt, ctx, 0x08B5F444u); G[4] = G[2] + 0x14u; G[16] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[16] + 0x10u); G[5] = 0xFFFFFFFFu; G[20] = G[18]; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[23]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[2] = word(rt, G[19] + 0x14u); G[2] -= 1u; put(rt, G[19] + 0x14u, G[2]); } while (G[21] != G[18]); } } G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// Initialises the sub-object at self+0xAC (its link words, the flag bytes and 0x78-0x84 cleared), runs the three calls
// 0x08B65660 / 0x08C771D4 / 0x08C54A7C, then 0x08C7835C; the last 0x08C54CFC runs on self's sub-object at the offset
// the first word of self gives, with flags 4 when 0x08C7835C returned 0.
void func_08C79610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x14u), G[21]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x18u), G[31]);

    const u32 self = G[4];
    const u32 part = self + 0xACu;
    const u32 link = self + 8u;
    const u32 table = 0x08CDC2F8u;
    G[17] = self;
    G[19] = G[5];
    G[20] = G[6];
    G[18] = link;
    G[16] = part;

    G[4] = part;
    call_here(rt, ctx, 0x08B65660u);

    G[5] = table;
    G[3] = word(rt, table + 4u);
    store8(part + 0x74u, 0u);
    G[2] = word(rt, G[3] - 0xCu);
    G[4] = word(rt, table + 8u);
    put(rt, part + 0x70u, 0u);
    G[2] = self + G[2];
    put(rt, G[2], G[4]);
    put(rt, self, 0x08CDC314u);
    put(rt, self + 0xACu, 0x08CDC328u);

    G[4] = link;
    store8(part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    put(rt, part + 0x84u, 0u);
    put(rt, self + 4u, 0u);
    call_here(rt, ctx, 0x08C771D4u);

    G[4] = part;
    G[5] = link;
    call_here(rt, ctx, 0x08C54A7Cu);

    G[4] = link;
    G[5] = G[19];
    G[6] = G[20] | 8u;
    call_here(rt, ctx, 0x08C7835Cu);
    const bool opened = G[2] != 0u;

    G[2] = word(rt, self);
    G[4] = word(rt, G[2] - 0xCu);
    G[4] = self + G[4];
    if (opened) {
        G[5] = 0u;
    } else {
        G[5] = word(rt, G[4] + 0x14u);
        G[5] |= 4u;
    }
    call_here(rt, ctx, 0x08C54CFCu);

    G[16] = word(rt, frame.at(0x0u));
    G[21] = word(rt, frame.at(0x14u));
    G[17] = word(rt, frame.at(0x4u));
    G[20] = word(rt, frame.at(0x10u));
    G[19] = word(rt, frame.at(0xCu));
    G[18] = word(rt, frame.at(0x8u));
}
// Flags the object in table slot (index-based) with 0x4000 in its word at +0xE0. Unless its float at +0x90 is <= 0 (or the
// vtable call 0x1A4 returns 0), calls vtable 0x1A8 on the object at slot 0 and then 0x08A0F0CC on the three following
// slots' objects, the last one as a tail call.
void func_0880DC94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0xCu), G[31]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0x0u), G[16]);

    const u32 table = G[4];
    const u32 index = G[5];
    G[17] = table;
    bool tail = false;
    G[2] = static_cast<std::int32_t>(index) < 0xA ? 1u : 0u;
    if (G[2] != 0u) {
        u32 lane = 0u;
        u32 pivot = 0x2Eu;
        if (static_cast<std::int32_t>(index) >= 0) {
            lane = index * 3u;
            pivot = index + 0x2Eu;
        }
        G[18] = lane;
        G[4] = word(rt, table + (pivot << 2) + 0x24u);
        G[16] = ((lane + 5u) << 2) + table;
        G[2] = word(rt, G[4] + 0xE0u);
        F[0] = 0.0f;
        G[2] |= 0x4000u;
        put(rt, G[4] + 0xE0u, G[2]);

        G[2] = word(rt, G[16] + 0x180u);
        F[1] = float_at(rt, G[2] + 0x90u);
        G[4] = G[2];
        bool go = F[1] <= F[0];
        if (!go) {
            G[3] = word(rt, G[2]);
            G[2] = word(rt, G[3] + 0x1A4u);
            call_here(rt, ctx, G[2]);
            go = G[2] != 0u;
        }
        if (go) {
            G[4] = word(rt, G[16] + 0x180u);
            G[3] = word(rt, G[4]);
            G[2] = word(rt, G[3] + 0x1A8u);
            G[5] = 0u;
            call_here(rt, ctx, G[2]);

            G[4] = word(rt, G[16] + 0x180u);
            G[16] = ((G[18] + 6u) << 2) + table;
            call_here(rt, ctx, 0x08A0F0CCu);

            G[4] = word(rt, G[16] + 0x180u);
            G[3] = word(rt, G[4]);
            G[2] = word(rt, G[3] + 0x1A8u);
            G[5] = 0u;
            call_here(rt, ctx, G[2]);

            G[4] = word(rt, G[16] + 0x180u);
            G[16] = ((G[18] + 7u) << 2) + table;
            call_here(rt, ctx, 0x08A0F0CCu);

            G[4] = word(rt, G[16] + 0x180u);
            G[3] = word(rt, G[4]);
            G[2] = word(rt, G[3] + 0x1A8u);
            G[5] = 0u;
            call_here(rt, ctx, G[2]);

            G[4] = word(rt, G[16] + 0x180u);
            tail = true;
        }
    }

    G[17] = word(rt, frame.at(0x4u));
    G[18] = word(rt, frame.at(0x8u));
    G[16] = word(rt, frame.at(0x0u));
    if (tail) jump(ctx, 0x08A0F0CCu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_289
} // namespace gt::game

#define HOT289(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_289::name, gt::ReturnKind::kind)
HOT289(0x08B16DA4u, func_08B16DA4, Word);
HOT289(0x08B2C504u, func_08B2C504, Word);
HOT289(0x08B30538u, func_08B30538, Word);
HOT289(0x08B395ACu, func_08B395AC, Word);
HOT289(0x08C11A30u, func_08C11A30, Word);
// HOT289(0x08C1C304u, func_08C1C304, Word);  // no comparable synthetic case yet
HOT289(0x08C1C4B8u, func_08C1C4B8, Word);
HOT289(0x08C79610u, func_08C79610, Word);
HOT289(0x0880DC94u, func_0880DC94, Word);
