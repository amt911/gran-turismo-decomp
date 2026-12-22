// Hot batch 178: thirteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_178 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// Base constructor, then the vtable; v0 is left holding the vtable.
void construct_with_vtable(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 base, u32 vtable) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, base, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}
// A member read; when set, `handler(member)` decides the result, otherwise `fallback` is (v0 and v1 both hold it).
void member_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 handler, u32 fallback) {
    const u32 member = word(rt, ctx.gpr[4] + 0x640u);
    u32 result = fallback;
    if (member != 0u) result = call(rt, ctx, handler, {member});
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}
// A string written through `0x089C9C34(slot)`, released (0x08A5B9EC) and its first word returned.
void take_first_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    call(rt, ctx, 0x089C9C34u, {slot});
    const u32 first = word(rt, slot);
    call(rt, ctx, 0x08A5B9ECu, {slot});
    ctx.gpr[2] = first;
}
// `0x08B85EB8(self, text, slot)`; returns self.
void format_into_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 text, u32 slot) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B85EB8u, {self, text, slot});
    ctx.gpr[2] = self;
}
// `callee(self, word(table + 8 + index * 4))`; returns self.
void call_with_table_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee) {
    const u32 self = ctx.gpr[4];
    const u32 entry = ctx.gpr[5] + (ctx.gpr[6] << 2);
    call(rt, ctx, callee, {self, word(rt, entry + 8u), entry});
    ctx.gpr[2] = self;
}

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

void func_0881FB28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2ACCu); G[8] = word(rt, 0x08CE2ACCu); G[3] = word(rt, G[5]); G[2] = word(rt, G[5] + 0xCu); G[6] = word(rt, G[5] + 4u); G[7] = word(rt, G[5] + 8u); G[4] = (G[4] << 4) + G[8]; put(rt, G[4] + 0xCu, G[2]); put(rt, G[4], G[3]); put(rt, G[4] + 4u, G[6]); put(rt, G[4] + 8u, G[7]); }
void func_08835300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A105B8u); G[2] = word(rt, G[16] + 0x60u) & 0x200u; if (G[2] != 0u) put(rt, G[16] + 0x78u, 0u); } G[16] = s0; }
// func_08835300 with other constants:
void func_089F65F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08A105B8u); G[2] = word(rt, G[16] + 0x60u) & 0x200u; if (G[2] != 0u) put(rt, G[16] + 0x78u, 0u); } G[16] = s0; }
void func_08835978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CBDCD8u);
    }
    tail_call(ctx, 0x0890FA6Cu, {self + 0x18u});
}
void func_0885D9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0u; G[3] = 0u; G[7] = 0xFFFFFFFFu; G[6] = 2u; do { G[2] = word(rt, G[4] + 0x118u); G[3] += 1u; G[4] += 4u; G[2] = (G[2] ^ G[7]) != 0u ? 1u : 0u; G[5] += G[2]; } while (G[3] != G[6]); G[2] = G[5]; }
void func_0885DA7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (G[5] << 2) + G[4]; G[6] = word(rt, G[2] + 0x118u); G[3] = G[5] << 6; G[2] = 0xFFFFFFFFu; G[5] <<= 4; G[3] -= G[5]; G[4] += 0xB8u; G[5] = 0u; if (G[6] != G[2]) G[5] = G[4] + G[3]; G[2] = G[5]; }
void func_0885F3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x0885F3C0u); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44BCu; } G[16] = s0; jump(ctx, 0x088D8B20u); }
void func_08863D58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088638B0u); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44DCu; } G[16] = s0; jump(ctx, 0x088D8CA8u); }
void func_088646E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08863D8Cu); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44A0u; } G[16] = s0; jump(ctx, 0x088D8F8Cu); }
void func_08864A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x0886473Cu); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44A0u; } G[16] = s0; jump(ctx, 0x088D8F8Cu); }
void func_088659D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08864B60u); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44DCu; } G[16] = s0; jump(ctx, 0x088D8CA8u); }
// Table entry at table + 4*index, table = word(a0 + 4): unless the byte at table + 0x68 is set, stores a2 at +0x50 and a3 at +0x58
// (a3 first becomes table + 0x60 when it is 0). v0 = table + 4*index; the early return leaves v0 = table.
void func_0886AFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 offset = ctx.gpr[5] << 2;
    const u32 table = word(rt, ctx.gpr[4] + 4u);
    const u32 flag = byte_at(rt, table + 0x68u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = flag;
    ctx.gpr[5] = offset;
    if (flag != 0u) return;
    put(rt, table + offset + 0x50u, ctx.gpr[6]);
    const u32 reloaded = word(rt, ctx.gpr[4] + 4u);
    if (ctx.gpr[7] == 0u) ctx.gpr[7] = reloaded + 0x60u;
    ctx.gpr[3] = reloaded + 0x60u;
    ctx.gpr[2] = reloaded + offset;
    put(rt, ctx.gpr[2] + 0x58u, ctx.gpr[7]);
}
// Clears the slots at +0x15C and +0x164. When the member at +0x40 is set and the member at +0x44 is not 0, tail-calls
// 0x08AF80BC(member, 0, +0x44 member). v1 = the +0x40 member on every path; v0 = the +0x44 member when it is read.
void func_08884D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x40u);
    put(rt, self + 0x15Cu, 0u);
    put(rt, self + 0x164u, 0u);
    ctx.gpr[3] = member;
    if (member == 0u) return;
    const u32 next = word(rt, self + 0x44u);
    ctx.gpr[2] = next;
    if (next == 0u) return;
    ctx.gpr[4] = member;
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = next;
    jump(ctx, 0x08AF80BCu);
}
// Bit test in a table at a0 + 0x198: for a1 (signed) in [0, 0x400), returns bit (a1 & 31) of the word at
// a0 + 0x198 + 4*(a1 >> 5); otherwise 0. v1 = (a1 < 0x400) signed on every path.
void func_08884D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const bool small = index < 0x400;
    ctx.gpr[3] = small ? 1u : 0u;
    ctx.gpr[2] = 0u;
    if (index < 0 || !small) return;
    const u32 slot = (sra(ctx.gpr[5], 5u) << 2) + ctx.gpr[4] + 0x198u;
    ctx.gpr[2] = sra(word(rt, slot), ctx.gpr[5] & 31u) & 1u;
}
// Replaces the low 12 bits of the word at +0x78 with a1's low 12 bits and stores it back. The member at +0x44 is the
// next object: when it is not 0, tail-calls 0x08AF8FF0(next, sign-extended 12-bit field, next). v0 = the new word, v1 = self.
void func_08884EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 next = word(rt, self + 0x44u);
    const u32 field = (word(rt, self + 0x78u) & ~0xFFFu) | (ctx.gpr[5] & 0xFFFu);
    ctx.gpr[3] = self;
    ctx.gpr[2] = field;
    put(rt, self + 0x78u, field);
    if (next == 0u) return;
    ctx.gpr[4] = next;
    ctx.gpr[5] = sext(field, 12u);
    ctx.gpr[6] = next;
    jump(ctx, 0x08AF8FF0u);
}
// The block at word(a0 + 0xC) + 0x50. a1 < 0 clears its +0x10 and bit 0 of its flags at +0x14; otherwise a1 is
// stored at +0x10 and bit 0 is set. v1 = the block; v0 = the new flags word.
void func_088852DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = word(rt, ctx.gpr[4] + 0xCu) + 0x50u;
    u32 flags = word(rt, block + 0x14u);
    ctx.gpr[3] = block;
    if (static_cast<s32>(ctx.gpr[5]) < 0) {
        put(rt, block + 0x10u, 0u);
        flags &= ~1u;
    } else {
        put(rt, block + 0x10u, ctx.gpr[5]);
        flags |= 1u;
    }
    put(rt, block + 0x14u, flags);
    ctx.gpr[2] = flags;
}
void func_088854A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, word(rt, G[4] + 0xCu) + 0x40u); G[3] = 0u; G[6] = 0u; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x30u); G[6] = word(rt, G[2] + 0x14u); G[3] = load8(G[2] + 0x13u); } G[2] = G[3]; G[3] = G[6]; }
// Calls 0x088936A4 from a 0xB0-byte frame: word 0 = 0x17, +8 = a2, +0xC = a3, +0x10 = the original a1; the frame
// address goes in a1 and a0 = word(a0 + 0x18). v0 = 0x17 at the call.
void func_0888B828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(0x10u), ctx.gpr[5]);
    ctx.gpr[2] = 0x17u;
    put(rt, frame.at(0u), ctx.gpr[2]);
    put(rt, frame.at(8u), ctx.gpr[6]);
    put(rt, frame.at(0xCu), ctx.gpr[7]);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[4] = word(rt, ctx.gpr[4] + 0x18u);
    call_here(rt, ctx, 0x088936A4u);
}
// Calls 0x08891460 on the object at word(self) + 0x14 (self kept in s0), then tail-calls 0x088DA7E8 with
// a0 = word(word(self) + 0x8C) read from the object after the call.
void func_08891574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = ctx.gpr[4];
        ctx.gpr[4] = word(rt, ctx.gpr[4]) + 0x14u;
        call_here(rt, ctx, 0x08891460u);
        ctx.gpr[2] = word(rt, ctx.gpr[16]);
        ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x8Cu);
    }
    ctx.gpr[16] = s0;
    jump(ctx, 0x088DA7E8u);
}
void func_08894680(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08898EE8u, 0x08CC1E08u);
    put(rt, self + 0x54u, 0u);
}
// Stores the unaligned little-endian word at a2 at +0x54 of the object at a0, calls 0x08898230 and returns its
// result plus a2 (a2 kept in s0 across the call).
void func_088947C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 source = ctx.gpr[6];
        ctx.gpr[16] = source;
        ctx.gpr[2] = byte_at(rt, source) | byte_at(rt, source + 1u) << 8 | byte_at(rt, source + 2u) << 16 | byte_at(rt, source + 3u) << 24;
        put(rt, ctx.gpr[4] + 0x54u, ctx.gpr[2]);
        call_here(rt, ctx, 0x08898230u);
        ctx.gpr[2] += ctx.gpr[16];
    }
    ctx.gpr[16] = s0;
}
void func_088B6664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x088B5D24u, {self});
    for (const u32 offset : {0x198u, 0x18Cu, 0x194u, 0x190u}) put(rt, self + offset, 0u);
}
// Byte state machine on the object at a0: when the byte at +0x24 is set, the byte at +0x198 is copied to +0x199;
// if it was below 2 it becomes 0, otherwise it becomes 1. v0 = the old byte (1 in the second case); v1 = (old < 2).
void func_088D0AD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = byte_at(rt, self + 0x24u);
    if (ctx.gpr[2] == 0u) return;
    const u32 state = byte_at(rt, self + 0x198u);
    ctx.gpr[2] = state;
    ctx.gpr[3] = state < 2u ? 1u : 0u;
    set_byte(rt, self + 0x199u, state);
    if (state < 2u) {
        set_byte(rt, self + 0x198u, 0u);
        return;
    }
    ctx.gpr[2] = 1u;
    set_byte(rt, self + 0x198u, 1u);
}
void func_088D6B38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    member_result(rt, ctx, 0x088E49D8u, 1u);
}
void func_088D9EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    member_result(rt, ctx, 0x088E511Cu, 0u);
}
void func_088D9F2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    member_result(rt, ctx, 0x088E7004u, 0u);
}
void func_088E412C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[4] &= 0xFFu; if (G[4] != 0u) { call_here(rt, ctx, 0x08B09760u); G[2] = 1u; } else { call_here(rt, ctx, 0x08B0976Cu); } }
void func_088E49EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = G[16]; call_here(rt, ctx, 0x08B0A3A4u); G[2] = 1u; } G[16] = s0; }
void func_088E52CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 target = ctx.gpr[5];
    const u32 flag = call(rt, ctx, 0x088E511Cu, {ctx.gpr[4]}) != 0u ? 1u : 0u;
    ctx.gpr[2] = flag;
    set_byte(rt, target + 0x19u, flag);
}
void func_088F0F68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = load16(G[4]); G[3] = 0u; if (G[2] == 0u) { G[2] = load8(G[4] + 2u); G[3] = 1u; if (G[2] == 0u) { G[2] = load8(G[4] + 3u) & 8u; if (G[2] != 0u) { G[2] = G[3]; return; } } G[3] = 0u; } G[2] = G[3]; }
// Float at index a2 of the table at word(a0 + 0x48) (entries 8 bytes, the second word points at floats indexed by a1 * 4).
// f0 = 0.0 unless a2 < the count at +0x44 (signed). v0 = 1 when in range, else 0 (and 0 is returned).
void func_08900E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[6];
    const u32 count = word(rt, self + 0x44u);
    const u32 scaled_index = index << 3;
    const u32 offset = ctx.gpr[5] << 2;
    const bool in_range = static_cast<s32>(index) < static_cast<s32>(count);
    ctx.gpr[2] = in_range ? 1u : 0u;
    ctx.gpr[3] = scaled_index;
    ctx.gpr[5] = offset;
    ctx.fpr[0] = 0.0f;
    if (!in_range) return;
    ctx.gpr[2] = word(rt, self + 0x48u) + scaled_index;
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 4u) + offset;
    ctx.fpr[0] = float_at(rt, ctx.gpr[3]);
}
// func_08900E14 with other constants:
void func_08900F20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[6];
    const u32 count = word(rt, self + 0x10u);
    const u32 scaled_index = index << 3;
    const u32 offset = ctx.gpr[5] << 2;
    const bool in_range = static_cast<s32>(index) < static_cast<s32>(count);
    ctx.gpr[2] = in_range ? 1u : 0u;
    ctx.gpr[3] = scaled_index;
    ctx.gpr[5] = offset;
    ctx.fpr[0] = 0.0f;
    if (!in_range) return;
    ctx.gpr[2] = word(rt, self + 0x14u) + scaled_index;
    ctx.gpr[3] = word(rt, ctx.gpr[2] + 4u) + offset;
    ctx.fpr[0] = float_at(rt, ctx.gpr[3]);
}
// Reset of the record at a0: unless its key (word at a0) already equals a1, sets key = a1, zeroes +0x10 and stores
// the largest finite float (0x7F7FFFFF) at +4, +8 and +0xC. f0 = that float on every path; v0 = the old key.
void func_089099B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = word(rt, self);
    const u32 max_float = 0x7F7FFFFFu;
    ctx.gpr[1] = max_float;
    ctx.gpr[2] = key;
    ctx.fpr[0] = std::bit_cast<float>(max_float);
    if (key == ctx.gpr[5]) return;
    put(rt, self + 4u, max_float);
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0xCu, max_float);
    put(rt, self + 8u, max_float);
}
// Scales the float vector at a1 (x, y, z, w) by the scalar f12 into the vector at a0; w is copied, not scaled.
// Products are taken in the operand order of the original. v0 = a0.
void func_0890E370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    ctx.gpr[2] = dst;
    ctx.fpr[1] = float_at(rt, src);
    ctx.fpr[1] = psp_mul(ctx.fpr[1], scale);
    put(rt, dst, bits_of(ctx.fpr[1]));
    ctx.fpr[0] = float_at(rt, src + 4u);
    ctx.fpr[0] = psp_mul(scale, ctx.fpr[0]);
    put(rt, dst + 4u, bits_of(ctx.fpr[0]));
    ctx.fpr[1] = float_at(rt, src + 8u);
    ctx.fpr[12] = psp_mul(scale, ctx.fpr[1]);
    put(rt, dst + 8u, bits_of(ctx.fpr[12]));
    ctx.fpr[0] = float_at(rt, src + 0xCu);
    put(rt, dst + 0xCu, bits_of(ctx.fpr[0]));
}
void func_089167B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = G[4] + 0x60u; G[16] = G[4]; ctx.fpr[12] = float_at(rt, G[4] + 0x18u); call_here(rt, ctx, 0x089164E8u); ctx.fpr[0] = float_at(rt, G[16] + 0x18u); put(rt, G[16] + 0xA0u, bits_of(ctx.fpr[0])); } G[16] = s0; }
void func_08917E90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x089271E8u, {word(rt, self + 8u), self});
    ctx.gpr[2] = word(rt, self + 0xCu);
    set_byte(rt, ctx.gpr[2] + 0x1FCFu, 0u);
}
void func_08917F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = (G[6] << 2) + G[5]; G[16] = G[4]; G[5] = word(rt, G[6] + 8u); call_here(rt, ctx, 0x08928194u); G[2] = G[16]; } G[16] = s0; }
void func_08917FAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_table_entry(rt, ctx, 0x089281B8u);
}
void func_0892125C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[4] + 0xCu; G[3] = G[4] + 0x1Cu; for (std::uint32_t offset = 0xCu; offset < 0x2Cu; offset += 4u) put(rt, G[4] + offset, 0u); G[2] = 1u; store8(G[4] + 0x2Cu, 1u); }
void func_08925B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 extra = ctx.gpr[6];
    call(rt, ctx, 0x08925B68u, {self});
    put(rt, self + 4u, extra);
}
void func_08927758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08927120u); G[3] = word(rt, G[2]); G[5] = G[16]; G[25] = word(rt, G[3] + 0x20u); G[4] = G[2]; } G[16] = s0; jump(ctx, G[25]); }
void func_08931C38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67A8u);
        call(rt, ctx, 0x08931B20u, {self});
    }
    tail_call(ctx, 0x08937B04u, {word(rt, self + 4u)});
}
// Reads a field chain off a0->+4: when the +8 field is 1 and the masked +0xC field equals it, tail-calls
// 0x0893A31C with a0 = a0+0xA0, a1 = the +0x18 field and a2 = 10; otherwise returns v0 = 1 (first test)
// or the masked +0xC field (second test).
void func_08939BC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 base = ctx.gpr[4] + 0xA0u;
    const u32 mode = word(rt, object + 8u);
    ctx.gpr[2] = 1u;
    if (mode != 1u) return;
    const u32 kind = word(rt, object + 0xCu) & 0xFu;
    ctx.gpr[2] = kind;
    if (kind != mode) return;
    tail_call(ctx, 0x0893A31Cu, {base, word(rt, object + 0x18u), 0xAu});
}
void func_0893A068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC6808u);
        call(rt, ctx, 0x08939FECu, {self});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 0x14u});
}
// Bounds-checks a1 against the signed +8 count and a1 >= 0, then returns the low word of the accumulator
// (hi:lo) + a1 * word(a0+0xC), with lo seeded from word(a0+0x10); v0 = 0 when out of range.
void func_0893A0D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    ctx.gpr[3] = 0u;
    if (index < 0 || index >= static_cast<s32>(word(rt, ctx.gpr[4] + 8u))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 stride = word(rt, ctx.gpr[4] + 0xCu);
    ctx.lo = word(rt, ctx.gpr[4] + 0x10u);
    const std::int64_t sum = static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) +
                             static_cast<std::int64_t>(index) * static_cast<std::int32_t>(stride);
    ctx.lo = static_cast<std::uint32_t>(sum);
    ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(sum) >> 32);
    ctx.gpr[3] = ctx.lo;
    ctx.gpr[2] = ctx.gpr[3];
}
// Converts the turn fraction at word(a0+8)+0x590 (in 1/60 units) into whole turns, truncating toward
// zero; stores the count at object+0x58E and leaves v0 and f0 holding it.
void func_08940120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 8u);
    const float scaled = psp_mul(float_at(rt, object + 0x590u), 60.0f);
    const float turns = scaled / std::bit_cast<float>(0x40C90FDBu);
    const s32 whole = trunc_w_s(turns);
    ctx.gpr[3] = object;
    ctx.gpr[2] = static_cast<u32>(whole);
    ctx.fpr[0] = std::bit_cast<float>(static_cast<u32>(whole));
    set_half(rt, object + 0x58Eu, static_cast<u32>(whole));
}
// Scales four floats in place: the a0 and a2 words by f13, the a1 and a3 words by f12, updating f13
// and f12 to the products.
void func_08941750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a = ctx.gpr[4];
    const u32 b = ctx.gpr[5];
    const u32 c = ctx.gpr[6];
    const u32 d = ctx.gpr[7];
    ctx.fpr[1] = psp_mul(float_at(rt, a), ctx.fpr[13]);
    put(rt, a, bits_of(ctx.fpr[1]));
    ctx.fpr[0] = float_at(rt, c);
    ctx.fpr[13] = psp_mul(ctx.fpr[13], ctx.fpr[0]);
    put(rt, c, bits_of(ctx.fpr[13]));
    ctx.fpr[0] = psp_mul(float_at(rt, b), ctx.fpr[12]);
    put(rt, b, bits_of(ctx.fpr[0]));
    ctx.fpr[1] = float_at(rt, d);
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[1]);
    put(rt, d, bits_of(ctx.fpr[12]));
}
// Clamps a byte value: a0 and a2 are taken modulo 256; when a2 < a0 the value becomes a2, when a0 < a1
// it becomes a1's low byte. Returns (value - value % a3) & 0xFF, with the quotient's remainder in ctx.hi.
void func_08944388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const u32 masked = ctx.gpr[4] & 0xFFu;
    const u32 alternative = ctx.gpr[6] & 0xFFu;
    const u32 low = ctx.gpr[5];
    const bool below_low = static_cast<s32>(masked) < static_cast<s32>(low);
    const bool other_less = static_cast<s32>(ctx.gpr[6]) < static_cast<s32>(masked);
    u32 value = masked;
    if (other_less) value = alternative;
    if (below_low) value = low & 0xFFu;
    ctx.gpr[3] = value - low;
    divide(ctx, ctx.gpr[3], ctx.gpr[7]);
    ctx.gpr[2] = (value - ctx.hi) & 0xFFu;
}
// Calls 0x08958904 on a0; when it reports success, returns word(self+8)+0x77C in f0 and v0, else f0 = 0
// with v0 = 0.
void func_08958940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08958904u);
    ctx.fpr[0] = 0.0f;
    if (ctx.gpr[2] != 0u) {
        const u32 member = word(rt, self + 8u);
        ctx.gpr[2] = member;
        ctx.fpr[0] = float_at(rt, member + 0x77Cu);
    }
}
void func_08961374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); for (;;) { if (G[3] == G[4]) return; G[2] = word(rt, G[3] + 8u); if (G[5] == G[2]) { G[5] = G[3]; jump(ctx, 0x08BDFFD0u); return; } G[3] = word(rt, G[3]); } }
void func_0897E39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[1] = float_at(rt, G[4] + 0x20Cu); G[1] = 0x3F666666u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[2] = float_at(rt, G[4] + 0x208u); ctx.fpr[1] = psp_mul(ctx.fpr[1], ctx.fpr[0]); G[2] = ctx.fpr[1] < ctx.fpr[2] ? 1u : 0u; }
void func_0897E3D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x089BD4DCu); G[4] = G[2]; G[5] = 0u; } if (G[2] == 0u) return; jump(ctx, 0x089A2BF8u); }
// Decrements the count at a0+0x4BC by a1 while the flag byte at a0+0x4C0 is set; clears both when the
// count reaches zero. Returns 1 when the count was decremented, else 0.
void func_0898D8A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 result = 0u;
    if (byte_at(rt, ctx.gpr[4] + 0x4C0u) != 0u) {
        const u32 count = word(rt, ctx.gpr[4] + 0x4BCu);
        const u32 remaining = count - ctx.gpr[5];
        if (static_cast<s32>(count) > 0) {
            put(rt, ctx.gpr[4] + 0x4BCu, remaining);
            result = 1u;
            if (static_cast<s32>(remaining) <= 0) {
                set_byte(rt, ctx.gpr[4] + 0x4C0u, 0u);
                put(rt, ctx.gpr[4] + 0x4BCu, 0u);
            }
        }
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}
void func_089A4250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x170u; G[4] += 0x16Cu; call_here(rt, ctx, 0x08BF63A8u); G[2] = (G[2] ^ G[16]) != 0u ? 1u : 0u; } G[16] = s0; }
void func_089BAC4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    take_first_word(rt, ctx, frame.at(0x0u));
}
void func_089BB23C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    take_first_word(rt, ctx, frame.at(0x0u));
}
// Copies the 4-float vector at a1 into a0+0x90 unless a1 already points there, then stores f12 at
// a0+0xA0; v0 = a0+0x90.
void func_089C19E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4] + 0x90u;
    if (dest != ctx.gpr[5]) {
        const u32 source = ctx.gpr[5];
        const float x = float_at(rt, source);
        const float w = float_at(rt, source + 0xCu);
        const float y = float_at(rt, source + 4u);
        const float z = float_at(rt, source + 8u);
        put(rt, ctx.gpr[4] + 0x90u, bits_of(x));
        put(rt, dest + 0xCu, bits_of(w));
        put(rt, dest + 4u, bits_of(y));
        put(rt, dest + 8u, bits_of(z));
    }
    put(rt, ctx.gpr[4] + 0xA0u, bits_of(ctx.fpr[12]));
    ctx.gpr[2] = dest;
}
// Bounds-checks a1 against the signed +0x154 field and a2 against the +0x158 field, then returns the low
// word of the accumulator (hi:lo) + a1 * word(a0+0x158) with lo seeded from a2; -1 when either fails.
void func_089E4DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (static_cast<s32>(ctx.gpr[5]) < static_cast<s32>(word(rt, ctx.gpr[4] + 0x154u))) {
        const u32 stride = word(rt, ctx.gpr[4] + 0x158u);
        if (static_cast<s32>(ctx.gpr[6]) < static_cast<s32>(stride)) {
            ctx.lo = ctx.gpr[6];
            const std::int64_t sum =
                static_cast<std::int64_t>((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) +
                static_cast<std::int64_t>(static_cast<std::int32_t>(ctx.gpr[5])) * static_cast<std::int32_t>(stride);
            ctx.lo = static_cast<std::uint32_t>(sum);
            ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(sum) >> 32);
            ctx.gpr[2] = ctx.lo;
            return;
        }
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_089F0A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_with_vtable(rt, ctx, 0x08A5B828u, 0x08CCFA50u);
    }
    tail_call(ctx, 0x08B0B06Cu, {self + 0xCu});
}
void func_08A21E6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CBE7F8u);
    }
    tail_call(ctx, 0x08AB8644u, {self + 0x14u});
}
void func_08A2A188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CBBAB0u);
    put(rt, self + 0x14u, 0u);
}
void func_08A36DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CD1C30u);
    }
    tail_call(ctx, 0x08B487ACu, {self + 0x14u});
}
void func_08A398F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CCC730u);
    }
    tail_call(ctx, 0x08C1B4D8u, {self + 0x14u});
}
void func_08A3CB7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        construct_with_vtable(rt, ctx, 0x08A76ACCu, 0x08CD1A10u);
    }
    tail_call(ctx, 0x08B28D34u, {self + 0x14u});
}
void func_08A40F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x30u; G[4] += 0x2Cu; call_here(rt, ctx, 0x08C1B84Cu); G[16] ^= G[2]; G[2] = G[16] != 0u ? 1u : 0u; } G[16] = s0; }
void func_08A4CF24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x2Cu); ctx.fpr[2] = float_at(rt, G[4] + 0x4Cu); ctx.fpr[1] = float_at(rt, G[4] + 0x54u); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[12]; ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[2]; put(rt, G[4] + 0x2Cu, bits_of(ctx.fpr[0])); G[2] = ctx.fpr[0] < ctx.fpr[1] ? 1u : 0u; }
// Zeroes five words at a0, then builds a small self-referential node at a0+0x14 whose +0xC and +0x10
// slots point to a0+0x18; v0 = a0+0x14, v1 = a0+0x18.
void func_08A50A7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(rt, self + offset, 0u);
    const u32 node = self + 0x14u;
    const u32 link = self + 0x18u;
    put(rt, node + 0x10u, link);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, node + 0xCu, link);
    ctx.gpr[3] = link;
    ctx.gpr[2] = node;
}
// func_08A50A7C with other constants:
void func_08A50A48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(rt, self + offset, 0u);
    const u32 node = self + 0x14u;
    const u32 link = self + 0x18u;
    put(rt, node + 0x10u, link);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, node + 0xCu, link);
    ctx.gpr[3] = link;
    ctx.gpr[2] = node;
}
void func_08A6AF88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    format_into_slot(rt, ctx, 0x08C8EDC4u, frame.at(0x0u));
}
// func_08A6AF88 with other constants:
void func_08A93804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    format_into_slot(rt, ctx, 0x08C8F77Cu, frame.at(0x0u));
}
void func_08AA45F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    format_into_slot(rt, ctx, 0x08CB2D80u, frame.at(0x0u));
}
void func_08A8DB94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[8] = G[7]; G[16] = G[4]; G[7] = G[6]; G[6] = G[5] + 0x20u; call_here(rt, ctx, 0x08A8D308u); G[2] = G[16]; } G[16] = s0; }
void func_08A9E1B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = (word(rt, G[4] + 0x24u) + 7u) & ~7u; G[3] = G[2] + 8u; put(rt, G[4] + 0x24u, G[3]); G[4] = word(rt, G[2]); G[5] = word(rt, G[2] + 4u); call_with(rt, ctx, 0x08B71EC8u, 0x10u); }
void func_08AA95E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] <<= 2; G[16] = G[4]; G[5] = word(rt, G[5] + 0x38u) + G[6]; call_here(rt, ctx, 0x08B88F44u); G[2] = G[16]; } G[16] = s0; }
void func_08AB2B1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A717ECu, 0x08CD5010u);
    put(rt, self + 0x24u, 0u);
}
void func_08AB54CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A70B1Cu, 0x08CD5240u);
    put(rt, self + 0x1Cu, 0u);
}
void func_08AB5EC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    construct_with_vtable(rt, ctx, 0x08A717ECu, 0x08CD5128u);
    put(rt, self + 0x24u, 0u);
}
void func_08AC0160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6450u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08AC00D8u); G[4] = G[16] + 4u; } G[16] = s0; jump(ctx, 0x08B28BE0u); }
void func_08AC263C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x20u) & ~3u; G[3] = 0x08CD65F0u; put(rt, G[4] + 0x20u, G[2]); put(rt, G[4], G[3]); for (std::uint32_t offset = 8u; offset < 0x20u; offset += 4u) put(rt, G[4] + offset, 0u); }
// func_08AC263C with other constants:
void func_08AC2608(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x20u) & ~3u; G[3] = 0x08CD65F0u; put(rt, G[4] + 0x20u, G[2]); put(rt, G[4], G[3]); for (std::uint32_t offset = 8u; offset < 0x20u; offset += 4u) put(rt, G[4] + offset, 0u); }
void func_08AC2F5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[6] = 1u; G[5] = G[2]; if (G[2] == 0u) return; G[3] = word(rt, G[4]); G[2] = 1u; store8(G[4] + 8u, 1u); G[2] = word(rt, G[3]); G[25] = word(rt, G[2] + 0x30u); G[4] = G[3]; jump(ctx, G[25]); }
// Searches the six-entry table at 0x08CFFD90 (stride 0x1C) for a0 == entry[0]: on a hit tail-calls
// 0x08B28C44 with the entry's +8 field, after six misses tail-calls 0x08B1B99C.
void func_08AC69C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0x08CFFD90u; G[3] = 0u; G[6] = 6u; for (;;) { G[2] = word(rt, G[5]); G[3] += 1u; if (G[4] == G[2]) { G[4] = word(rt, G[5] + 8u); jump(ctx, 0x08B28C44u); return; } G[5] += 0x1Cu; if (G[3] == G[6]) break; } jump(ctx, 0x08B1B99Cu); }
// Returns the element at index*48 in the array at word(a0+0x14), or 0 when a1 is negative or outside the
// unsigned count at word(a0+0x10).
void func_08AD393C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 base = ctx.gpr[4];
    if (static_cast<s32>(index) < 0 || index >= word(rt, base + 0x10u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[2] = word(rt, base + 0x14u) + ((index << 6) - (index << 4));
}
void func_08AE5BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x34u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = word(rt, G[16] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[16] = s0; }
// Scans four signed 16-bit fields starting at a0+0x20 (stride 0xC); returns 1 on the first non-zero
// field, else 0.
void func_08AE87C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 address = ctx.gpr[4] + 0x20u;
    u32 count = 0u;
    s32 value = static_cast<s32>(signed_half(rt, address));
    for (;;) {
        ++count;
        address += 0xCu;
        if (value != 0) {
            ctx.gpr[2] = 1u;
            return;
        }
        if (count >= 4u) {
            ctx.gpr[2] = 0u;
            return;
        }
        value = static_cast<s32>(signed_half(rt, address));
    }
}
void func_08AEDC44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = 0x08C92370u; call_here(rt, ctx, 0x08AEDA20u); if (G[2] != 0u) store8(G[2] + 0x3Bu, G[16]); } G[16] = s0; }
void func_08AEDCF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[5] = 0u; call_here(rt, ctx, 0x08AEDA20u); G[4] = G[2]; G[2] = 0u; G[3] = 0u; if (G[4] == 0u) return; G[2] = word(rt, G[4] + 0x60A8u); G[3] = word(rt, G[4] + 0x60ACu); }
void func_08AEEE1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; G[8] = G[7]; G[6] = G[5]; G[7] = G[2]; G[5] = 0u; G[9] = 0u; G[10] = 0u; call_with(rt, ctx, 0x08AEED10u, 0x10u); }
void func_08AF5668(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = load16(G[4] + 0x9Au); G[4] = word(rt, G[4] + 0xA0u); call_here(rt, ctx, 0x08C3FE50u); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) G[3] = word(rt, G[2] + 4u); G[2] = G[3]; }
// Fills a descriptor at a1 from the header at a0: +0 points to a0, +0xC to a1+0x30, and +0x14 / +0x10
// advance by the two 16-bit counts at a0+0x20 and a0+0x1E (times 4); v0 = a1.
void func_08AF7FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 header = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    u32 cursor = out + 0x30u;
    put(rt, out + 0xCu, cursor);
    cursor += static_cast<u32>(half_at(rt, header + 0x20u)) << 2;
    put(rt, out + 0x14u, cursor);
    const u32 second = static_cast<u32>(half_at(rt, header + 0x1Eu));
    put(rt, out, header);
    cursor += second << 2;
    put(rt, out + 0x10u, cursor);
    ctx.gpr[2] = out;
}
void func_08AFB4E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08AFB360u); G[2] = 0x08CD77F0u; put(rt, G[16], G[2]); G[4] = G[16] + 0x2Cu; } G[16] = s0; jump(ctx, 0x08B52B48u); }
void func_08B09320(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[4] + 0xD4u; for (std::uint32_t offset = 0u; offset < 0x2Cu; offset += 4u) put(rt, G[2] + offset, 0u); }
void func_08B09360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B31AB4u); G[2] = G[2] != 0u ? 1u : 0u; store8(G[16] + 0x11Du, G[2]); } G[16] = s0; }
// Clears the byte at self+8, calls 0x08B35254 on word(self+0xC), then zeroes self+0x10 and self+0xC.
void func_08B0B120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = word(rt, self + 0xCu);
    set_byte(rt, self + 8u, 0u);
    call_here(rt, ctx, 0x08B35254u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0xCu, 0u);
}
// Zeroes a 0x24-byte object at a0 and tail-calls 0x08B17E84 with a0 = the object + 0x24.
void func_08B0CE24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0x20u, 0u);
    ctx.gpr[2] = self;
    tail_call(ctx, 0x08B17E84u, {self + 0x24u});
}
void func_08B10048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[7] &= 0xFFu; G[8] = G[7]; G[7] = frame.at(0u); for (std::uint32_t offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame.at(offset), 0u); call_here(rt, ctx, 0x08B0F840u); }
// When word(self+0x38) is non-null, calls 0x08B0DF0C on the object first; then tail-calls 0x08B0DEB0
// with the same object.
void func_08B1029C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x38u) != 0u) {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x08B0DF0Cu);
        }
    }
    tail_call(ctx, 0x08B0DEB0u, {self});
}
void func_08B14EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; call_here(rt, ctx, 0x08C7A868u); G[4] = G[2]; } if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 0u; return; } jump(ctx, 0x08B1830Cu); }
void func_08B14F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; call_here(rt, ctx, 0x08C7A878u); G[4] = G[2]; } if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 0u; return; } jump(ctx, 0x08B1830Cu); }
void func_08B15988(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B0C304u); G[2] = 0x08B15FC0u; put(rt, G[16] + 0x18u, G[2]); put(rt, G[16] + 0x1Cu, 0u); } G[16] = s0; }
void func_08B15C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B0E008u); G[2] = 0x08CD9088u; put(rt, G[16], G[2]); G[4] = G[16] + 0xF8u; } G[16] = s0; jump(ctx, 0x08B15C30u); }
void func_08B17C44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B11830u); G[2] = 0x08CD91C8u; put(rt, G[16], G[2]); G[4] = G[16] + 0xA0u; } G[16] = s0; jump(ctx, 0x08C4C82Cu); }
void func_08B18B98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; if (G[4] == G[5]) return; G[6] = G[4]; do { G[4] = sext(load8(G[6]), 8u); G[3] = G[2] << 3; G[2] = (G[2] << 1) + G[3] + G[4]; G[6] += 1u; G[2] -= 0x30u; } while (G[6] != G[5]); }
void func_08B1935C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B19354u); if (G[2] != 0u) return; } G[2] = 0u; }
void func_08B1D7BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = G[4]; G[4] = 0x08D68A94u; call_with(rt, ctx, 0x08B1DEB4u, 0x10u); G[3] = 0u; if (G[2] != 0u) G[3] = word(rt, G[2]); G[2] = G[3] != 0u ? 1u : 0u; }
void func_08B1FDD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 4u); G[5] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08B1FC48u); G[2] = G[16]; } G[16] = s0; }
void func_08B1FE04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[4] + 8u); G[5] = G[16]; if (G[16] != 0u) call_here(rt, ctx, 0x08B1FC48u); G[2] = G[16]; } G[16] = s0; }
// Fills 0x100 half-words starting at word(a0+0x14) with 0xFFFF, then sets a0+0x1E = 0x8000 and
// a0+0x1C = 0x7FFF; v0 = 0xFFFF8000, v1 = 0x7FFF.
void func_08B272A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (u32 offset = 0u; offset != 0x200u; offset += 2u) {
        set_half(rt, word(rt, ctx.gpr[4] + 0x14u) + offset, 0xFFFFFFFFu);
    }
    set_half(rt, ctx.gpr[4] + 0x1Eu, 0xFFFF8000u);
    set_half(rt, ctx.gpr[4] + 0x1Cu, 0x7FFFu);
    ctx.gpr[3] = 0x7FFFu;
    ctx.gpr[2] = 0xFFFF8000u;
}
void func_08B28E04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { (void)rt; ctx.fpr[2] = ctx.fpr[12] / ctx.fpr[13]; ctx.fpr[0] = 0.0f; G[4] &= 0xFFu; const bool negative = ctx.fpr[12] < ctx.fpr[0]; ctx.fpr[1] = std::bit_cast<float>(trunc_w_s(ctx.fpr[2])); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[1]))); ctx.fpr[0] = psp_mul(ctx.fpr[13], ctx.fpr[0]); ctx.fpr[0] = ctx.fpr[12] - ctx.fpr[0]; if (G[4] == 0u) return; if (negative) ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[13]; }
// When the flag at a0+0x40 is already 1, returns 1; otherwise sets it and tail-calls 0x08B7A3BC with
// a0 = word(a0+0x44), a1 = word(a0+0x48), a2 = 8 and a3 = 0x08B2B8EC.
void func_08B2BB10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = word(rt, self + 0x40u);
    if (flag == 1u) {
        ctx.gpr[2] = flag;
        return;
    }
    const u32 arg0 = word(rt, self + 0x44u);
    const u32 arg1 = word(rt, self + 0x48u);
    put(rt, self + 0x40u, 1u);
    tail_call(ctx, 0x08B7A3BCu, {arg0, arg1, 8u, 0x08B2B8ECu});
}
void func_08B318E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = G[4]; G[4] = 0x08CB549Cu; G[5] = 1u; G[7] = 0u; call_with(rt, ctx, 0x08C7A930u, 0x10u); G[3] = 0u; if (static_cast<std::int32_t>(G[2]) < 0) G[2] = 0u; }
void func_08B32EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B219B0u); G[2] = 0x08CDA840u; put(rt, G[16], G[2]); G[4] = G[16] + 4u; } G[16] = s0; jump(ctx, 0x08B34DA8u); }
// Calls 0x08B34DA8 on a0, then clears the words at +0x14, +8, +0x10 and the byte at +0xC.
void func_08B331B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x08B34DA8u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 8u, 0u);
    set_byte(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
}
void func_08B3E744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 field14 = word(rt, src + 0x14u);
    const u32 field0 = word(rt, src);
    const u32 field4 = word(rt, src + 4u);
    const u32 fieldC = word(rt, src + 0xCu);
    const u32 field10 = word(rt, src + 0x10u);
    put(rt, dst + 0x14u, field14);
    put(rt, dst, field0);
    put(rt, dst + 4u, field4);
    put(rt, dst + 0xCu, fieldC);
    put(rt, dst + 0x10u, field10);
    set_byte(rt, dst + 8u, 0u);
    set_byte(rt, dst + 9u, 0u);
    ctx.gpr[2] = field14;
}
// Copies the five live words of an 0x18-byte record from a1 to a0 and clears its two flag bytes (+0x8, +0x9); v0 = the source's +0x14 word.
void func_08B40A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(8u), G[6]); G[7] = frame.at(0u); G[6] = 4u; G[8] = 0xCu; G[9] = 1u; put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08B40950u); }
// Stores a non-negative 16-bit value into a per-index halfword table at base+0x948 when index < 0x20; v0 = 1 when stored, else 0.
void func_08B40B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = sext(ctx.gpr[5], 16u);
    const u32 value = sext(ctx.gpr[6], 16u);
    u32 result = 0u;
    if (static_cast<s32>(index) < 0x20) {
        const u32 slot = (index << 1) + ctx.gpr[4];
        if (static_cast<s32>(value) >= 0) {
            set_half(rt, slot + 0x948u, value);
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}
// Virtual call through the object's vtable (+0xA4) with a1 = -1, then continues at 08B1FDA4 with a0 = object + 0x2C.
void func_08B46628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 method = word(rt, word(rt, self) + 0xA4u);
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, method);
    }
    tail_call(ctx, 0x08B1FDA4u, {self + 0x2Cu});
}
// Maps the state word read from *a0 to one of three constant addresses: 0 -> 0x08CB5708, 1 -> 0x08CB56FC, else 0x08CB5704.
void func_08B48E10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 state = word(rt, ctx.gpr[4]);
    u32 result = 0x08CB5704u;
    if (state == 0u) result = 0x08CB5708u;
    else if (state == 1u) result = 0x08CB56FCu;
    ctx.gpr[2] = result;
}
// Maps the state word read from *a0 to one of three constant addresses: 0 -> 0x08CB5710, 1 -> 0x08CB570C, else 0x08CB5704.
void func_08B48E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 state = word(rt, ctx.gpr[4]);
    u32 result = 0x08CB5704u;
    if (state == 0u) result = 0x08CB5710u;
    else if (state == 1u) result = 0x08CB570Cu;
    ctx.gpr[2] = result;
}
// Maps the state word read from *a0 to one of three constant addresses: 0 -> 0x08CB5710, 1 -> 0x08CB56FC, else 0x08CB5704.
void func_08B48E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 state = word(rt, ctx.gpr[4]);
    u32 result = 0x08CB5704u;
    if (state == 0u) result = 0x08CB5710u;
    else if (state == 1u) result = 0x08CB56FCu;
    ctx.gpr[2] = result;
}
void func_08B55EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B55E30u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B566E0u); } G[16] = s0; }
// Reads a base-128 varint from the byte pointer a0 (advancing it) into *a1; v0 = the pointer past the last byte.
void func_08B63614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 shift = 0u;
    u32 value = 0u;
    bool more;
    do {
        const u32 byte = byte_at(rt, ctx.gpr[4]);
        ctx.gpr[4] += 1u;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
        more = (byte & 0x80u) != 0u;
    } while (more);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = ctx.gpr[4];
}
// Reads a base-128 varint from the byte pointer a0 (advancing it) into *a1; v0 = the pointer past the last byte.
void func_08B727A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 shift = 0u;
    u32 value = 0u;
    bool more;
    do {
        const u32 byte = byte_at(rt, ctx.gpr[4]);
        ctx.gpr[4] += 1u;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
        more = (byte & 0x80u) != 0u;
    } while (more);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = ctx.gpr[4];
}
// Reads a base-128 varint from the byte pointer a0 (advancing it) into *a1; v0 = the pointer past the last byte.
void func_08B75D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 shift = 0u;
    u32 value = 0u;
    bool more;
    do {
        const u32 byte = byte_at(rt, ctx.gpr[4]);
        ctx.gpr[4] += 1u;
        value |= (byte & 0x7Fu) << (shift & 31u);
        shift += 7u;
        more = (byte & 0x80u) != 0u;
    } while (more);
    put(rt, ctx.gpr[5], value);
    ctx.gpr[2] = ctx.gpr[4];
}
void func_08B76A8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bool tail = false; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); if (G[2] != 0u) { call_here(rt, ctx, 0x08B76A84u); G[4] = G[2]; tail = true; } } if (tail) jump(ctx, 0x08B35254u); }
void func_08B815FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = 1u; call_here(rt, ctx, 0x08B82260u); G[3] = 1u; put(rt, G[2] + 0x10u, 1u); put(rt, G[2] + 0x14u, G[16]); } G[16] = s0; }
// Copies 8-byte records from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
void func_08B8E770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dst = ctx.gpr[6];
    while (src != end) {
        if (dst != 0u) {
            put(rt, dst, word(rt, src));
            put(rt, dst + 4u, word(rt, src + 4u));
        }
        src += 8u;
        dst += 8u;
    }
    ctx.gpr[2] = dst;
}
// Runs 0x088CE544(self), then returns the float at self+0x10C: its bits in v1, the float in f0.
void func_08BAA4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x30u);
        call(rt, ctx, 0x088CE544u, {self});
        const float value = float_at(rt, self + 0x10Cu);
        put(rt, frame.at(0xCu), bits_of(value));
        ctx.fpr[0] = value;
        ctx.gpr[3] = word(rt, frame.at(0xCu));
    }
}
// Copies four floats from a1 into the object pointed to by *a0 (re-reading *a0 for each element); v0 = *a0.
void func_08BAD978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 src = ctx.gpr[5];
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        put(rt, word(rt, ctx.gpr[4]) + offset, bits_of(float_at(rt, src + offset)));
    }
    ctx.gpr[2] = word(rt, ctx.gpr[4]);
}
// Subtracts the three floats at a1 from those at a0 in place: a0[i] -= a1[i].
void func_08BAE330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        put(rt, dst + offset, bits_of(float_at(rt, dst + offset) - float_at(rt, src + offset)));
    }
}
// func_08BAE330 with other constants:
void func_088F6314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        put(rt, dst + offset, bits_of(float_at(rt, dst + offset) - float_at(rt, src + offset)));
    }
}
void func_08BD2A80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { for (std::uint32_t offset = 0u; offset < 0x10u; offset += 4u) { G[2] = word(rt, G[5]); ctx.fpr[0] = float_at(rt, G[2] + offset); put(rt, G[4] + offset, bits_of(ctx.fpr[0])); } }
void func_08BD2B14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[6]); G[6] = 0u; put(rt, frame.at(0x1Cu), G[7]); put(rt, frame.at(0x20u), G[8]); put(rt, frame.at(0x24u), G[9]); put(rt, frame.at(0x28u), G[10]); put(rt, frame.at(0x2Cu), G[11]); call_here(rt, ctx, 0x08BBD0E4u); }
// Copies bytes in pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
void func_08BDD978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dst = ctx.gpr[6];
    while (src != end) {
        if (dst != 0u) {
            set_byte(rt, dst, byte_at(rt, src));
            set_byte(rt, dst + 1u, byte_at(rt, src + 1u));
        }
        src += 2u;
        dst += 2u;
    }
    ctx.gpr[2] = dst;
}
// Copies bytes in pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
void func_08BDD9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dst = ctx.gpr[6];
    while (src != end) {
        if (dst != 0u) {
            set_byte(rt, dst, byte_at(rt, src));
            set_byte(rt, dst + 1u, byte_at(rt, src + 1u));
        }
        src += 2u;
        dst += 2u;
    }
    ctx.gpr[2] = dst;
}
// Copies 8-byte float pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
void func_08BF0C9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dst = ctx.gpr[6];
    while (src != end) {
        if (dst != 0u) {
            put(rt, dst, bits_of(float_at(rt, src)));
            put(rt, dst + 4u, bits_of(float_at(rt, src + 4u)));
        }
        src += 8u;
        dst += 8u;
    }
    ctx.gpr[2] = dst;
}
void func_08C01F20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[6]; if (G[4] != G[5]) { G[2] = G[5] - G[4]; G[5] = G[6] + G[2]; do { if (G[3] != 0u) { G[2] = load8(G[4]); store8(G[3], G[2]); } G[3] += 1u; G[4] += 1u; } while (G[3] != G[5]); } G[2] = G[3]; }
void func_08C1B4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08C1B474u); G[2] = 0x08CD1E60u; put(rt, G[16], G[2]); G[4] = G[16] + 0x110u; } G[16] = s0; jump(ctx, 0x08B28DCCu); }
void func_08C24838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = sext(G[6], 8u); G[6] = G[7]; call_here(rt, ctx, 0x08C19348u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C3181C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08C31414u); G[6] = G[2]; G[4] = G[16]; G[7] = G[3]; } G[16] = s0; jump(ctx, 0x08C317F4u); }
void func_08C319A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08C31504u); G[6] = G[2]; G[4] = G[16]; G[7] = G[3]; } G[16] = s0; jump(ctx, 0x08C3197Cu); }
void func_08C3FBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { for (std::uint32_t offset = 0u; offset < 0x10u; offset += 4u) { G[2] = word(rt, G[5]); ctx.fpr[0] = float_at(rt, G[2] + offset); put(rt, G[4] + offset, bits_of(ctx.fpr[0])); } }
// Copies 0xC-byte records from a2 into [a0, a1); v0 = the source's first word (constant across the copy).
void func_08C40904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 dst = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 src = ctx.gpr[6];
    if (dst == end) return;
    const u32 first = word(rt, src);
    for (;;) {
        put(rt, dst, first);
        put(rt, dst + 4u, word(rt, src + 4u));
        put(rt, dst + 8u, word(rt, src + 8u));
        dst += 0xCu;
        if (end == dst) break;
    }
    ctx.gpr[2] = first;
}
// Copies 4-byte records (two halfwords) from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
void func_08C4AD60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dst = ctx.gpr[6];
    while (src != end) {
        if (dst != 0u) {
            set_half(rt, dst, half_at(rt, src));
            set_half(rt, dst + 2u, half_at(rt, src + 2u));
        }
        src += 4u;
        dst += 4u;
    }
    ctx.gpr[2] = dst;
}
void func_08C55560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C55594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C6FE74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C6FEA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C747B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = sext(G[6], 8u); G[6] = G[7]; call_here(rt, ctx, 0x08C746F0u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C747E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = sext(G[6], 8u); G[6] = G[7]; call_here(rt, ctx, 0x08C746F0u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C7481C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[16] = G[4]; G[5] = 0u; G[4] = 0u; call_here(rt, ctx, 0x08C746F0u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C74850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[16] = G[4]; G[5] = 0u; G[4] = 0u; call_here(rt, ctx, 0x08C746F0u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C74968(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C7488Cu); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C74ACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C7488Cu); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C7499C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6] + G[5]; G[6] = G[7]; call_here(rt, ctx, 0x08C7488Cu); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C749D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6] + G[5]; G[6] = G[7]; call_here(rt, ctx, 0x08C7488Cu); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C766B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C765E8u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C7671C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C765E8u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C7682C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C76750u); put(rt, G[16], G[2]); } G[16] = s0; }
void func_08C76A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C76750u); put(rt, G[16], G[2]); } G[16] = s0; }
// Swaps the two intrusive-list nodes at *a0 and *a1, clearing a negative reference count at each node's -4 word; v0 = the second node's -4 word.
void func_08C766E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4]);
    if (static_cast<s32>(word(rt, first - 4u)) < 0) put(rt, first - 4u, 0u);
    const u32 second = word(rt, ctx.gpr[5]);
    const u32 count = word(rt, second - 4u);
    put(rt, ctx.gpr[4], second);
    if (static_cast<s32>(count) < 0) put(rt, second - 4u, 0u);
    put(rt, ctx.gpr[5], first);
    ctx.gpr[2] = count;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_178
} // namespace gt::game

#define HOT178(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_178::name, gt::ReturnKind::kind)
// HOT178(0x0881FB28u, func_0881FB28, Word);  // no comparable synthetic case yet
HOT178(0x08835300u, func_08835300, Word);
HOT178(0x089F65F0u, func_089F65F0, Word);
HOT178(0x08835978u, func_08835978, Word);
HOT178(0x0885D9E4u, func_0885D9E4, Word);
HOT178(0x0885DA7Cu, func_0885DA7C, Word);
// HOT178(0x0885F3C8u, func_0885F3C8, Word);  // no comparable synthetic case yet
// HOT178(0x08863D58u, func_08863D58, Word);  // no comparable synthetic case yet
// HOT178(0x088646E4u, func_088646E4, Word);  // no comparable synthetic case yet
// HOT178(0x08864A40u, func_08864A40, Word);  // no comparable synthetic case yet
// HOT178(0x088659D0u, func_088659D0, Word);  // no comparable synthetic case yet
HOT178(0x0886AFC8u, func_0886AFC8, Word);
HOT178(0x08884D38u, func_08884D38, Word);
HOT178(0x08884D6Cu, func_08884D6C, Word);
HOT178(0x08884EB4u, func_08884EB4, Word);
HOT178(0x088852DCu, func_088852DC, Word);
HOT178(0x088854A8u, func_088854A8, DoubleWord);
HOT178(0x0888B828u, func_0888B828, Word);
HOT178(0x08891574u, func_08891574, Word);
HOT178(0x08894680u, func_08894680, Word);
HOT178(0x088947C4u, func_088947C4, Word);
HOT178(0x088B6664u, func_088B6664, Word);
HOT178(0x088D0AD8u, func_088D0AD8, Word);
HOT178(0x088D6B38u, func_088D6B38, Word);
HOT178(0x088D9EF8u, func_088D9EF8, Word);
HOT178(0x088D9F2Cu, func_088D9F2C, Word);
HOT178(0x088E412Cu, func_088E412C, Word);
HOT178(0x088E49ECu, func_088E49EC, Word);
HOT178(0x088E52CCu, func_088E52CC, Word);
HOT178(0x088F0F68u, func_088F0F68, Word);
HOT178(0x08900E14u, func_08900E14, Float);
HOT178(0x08900F20u, func_08900F20, Float);
HOT178(0x089099B8u, func_089099B8, Word);
HOT178(0x0890E370u, func_0890E370, Word);
// HOT178(0x089167B4u, func_089167B4, Word);  // no comparable synthetic case yet
HOT178(0x08917E90u, func_08917E90, Word);
// HOT178(0x08917F78u, func_08917F78, Word);  // no comparable synthetic case yet
HOT178(0x08917FACu, func_08917FAC, Word);
HOT178(0x0892125Cu, func_0892125C, Word);
HOT178(0x08925B70u, func_08925B70, Word);
HOT178(0x08927758u, func_08927758, Word);
HOT178(0x08931C38u, func_08931C38, Word);
HOT178(0x08939BC0u, func_08939BC0, Word);
HOT178(0x0893A068u, func_0893A068, Word);
HOT178(0x0893A0D0u, func_0893A0D0, Word);
HOT178(0x08940120u, func_08940120, Word);
HOT178(0x08941750u, func_08941750, Word);
HOT178(0x08944388u, func_08944388, Word);
HOT178(0x08958940u, func_08958940, Float);
// HOT178(0x08961374u, func_08961374, Word);  // no comparable synthetic case yet
HOT178(0x0897E39Cu, func_0897E39C, Word);
HOT178(0x0897E3D0u, func_0897E3D0, Word);
HOT178(0x0898D8A0u, func_0898D8A0, Word);
HOT178(0x089A4250u, func_089A4250, Word);
HOT178(0x089BAC4Cu, func_089BAC4C, Word);
HOT178(0x089BB23Cu, func_089BB23C, Word);
HOT178(0x089C19E8u, func_089C19E8, Word);
HOT178(0x089E4DE0u, func_089E4DE0, Word);
HOT178(0x089F0A28u, func_089F0A28, Word);
HOT178(0x08A21E6Cu, func_08A21E6C, Word);
HOT178(0x08A2A188u, func_08A2A188, Word);
HOT178(0x08A36DA4u, func_08A36DA4, Word);
HOT178(0x08A398F4u, func_08A398F4, Word);
HOT178(0x08A3CB7Cu, func_08A3CB7C, Word);
HOT178(0x08A40F7Cu, func_08A40F7C, Word);
HOT178(0x08A4CF24u, func_08A4CF24, Word);
HOT178(0x08A50A7Cu, func_08A50A7C, Word);
HOT178(0x08A50A48u, func_08A50A48, Word);
HOT178(0x08A6AF88u, func_08A6AF88, Word);
HOT178(0x08A93804u, func_08A93804, Word);
HOT178(0x08AA45F8u, func_08AA45F8, Word);
// HOT178(0x08A8DB94u, func_08A8DB94, Word);  // no comparable synthetic case yet
HOT178(0x08A9E1B0u, func_08A9E1B0, Word);
HOT178(0x08AA95E8u, func_08AA95E8, Word);
HOT178(0x08AB2B1Cu, func_08AB2B1C, Word);
HOT178(0x08AB54CCu, func_08AB54CC, Word);
HOT178(0x08AB5EC8u, func_08AB5EC8, Word);
// HOT178(0x08AC0160u, func_08AC0160, Word);  // no comparable synthetic case yet
HOT178(0x08AC263Cu, func_08AC263C, Word);
HOT178(0x08AC2608u, func_08AC2608, Word);
HOT178(0x08AC2F5Cu, func_08AC2F5C, Word);
// HOT178(0x08AC69C0u, func_08AC69C0, Word);  // no comparable synthetic case yet
HOT178(0x08AD393Cu, func_08AD393C, Word);
HOT178(0x08AE5BA8u, func_08AE5BA8, Word);
HOT178(0x08AE87C4u, func_08AE87C4, Word);
HOT178(0x08AEDC44u, func_08AEDC44, Word);
HOT178(0x08AEDCF4u, func_08AEDCF4, DoubleWord);
// HOT178(0x08AEEE1Cu, func_08AEEE1C, Word);  // no comparable synthetic case yet
HOT178(0x08AF5668u, func_08AF5668, Word);
HOT178(0x08AF7FF8u, func_08AF7FF8, Word);
HOT178(0x08AFB4E8u, func_08AFB4E8, Word);
HOT178(0x08B09320u, func_08B09320, Word);
HOT178(0x08B09360u, func_08B09360, Word);
HOT178(0x08B0B120u, func_08B0B120, Word);
HOT178(0x08B0CE24u, func_08B0CE24, Word);
HOT178(0x08B10048u, func_08B10048, Word);
HOT178(0x08B1029Cu, func_08B1029C, Word);
// HOT178(0x08B14EC0u, func_08B14EC0, Word);  // no comparable synthetic case yet
// HOT178(0x08B14F64u, func_08B14F64, Word);  // no comparable synthetic case yet
HOT178(0x08B15988u, func_08B15988, Word);
HOT178(0x08B15C84u, func_08B15C84, Word);
HOT178(0x08B17C44u, func_08B17C44, Word);
HOT178(0x08B18B98u, func_08B18B98, Word);
HOT178(0x08B1935Cu, func_08B1935C, Word);
HOT178(0x08B1D7BCu, func_08B1D7BC, Word);
HOT178(0x08B1FDD0u, func_08B1FDD0, Word);
HOT178(0x08B1FE04u, func_08B1FE04, Word);
HOT178(0x08B272A0u, func_08B272A0, Word);
HOT178(0x08B28E04u, func_08B28E04, Float);
HOT178(0x08B2BB10u, func_08B2BB10, Word);
HOT178(0x08B318E4u, func_08B318E4, Word);
HOT178(0x08B32EC4u, func_08B32EC4, Word);
HOT178(0x08B331B0u, func_08B331B0, Word);
HOT178(0x08B3E744u, func_08B3E744, Word);
HOT178(0x08B40A40u, func_08B40A40, Word);
HOT178(0x08B40B48u, func_08B40B48, Word);
HOT178(0x08B46628u, func_08B46628, Word);
HOT178(0x08B48E10u, func_08B48E10, Word);
HOT178(0x08B48E44u, func_08B48E44, Word);
HOT178(0x08B48E78u, func_08B48E78, Word);
HOT178(0x08B55EC0u, func_08B55EC0, Word);
HOT178(0x08B63614u, func_08B63614, Word);
HOT178(0x08B727A4u, func_08B727A4, Word);
HOT178(0x08B75D14u, func_08B75D14, Word);
// HOT178(0x08B76A8Cu, func_08B76A8C, Word);  // no comparable synthetic case yet
HOT178(0x08B815FCu, func_08B815FC, Word);
HOT178(0x08B8E770u, func_08B8E770, Word);
HOT178(0x08BAA4ACu, func_08BAA4AC, DoubleWord);
HOT178(0x08BAD978u, func_08BAD978, Word);
HOT178(0x08BAE330u, func_08BAE330, Word);
HOT178(0x088F6314u, func_088F6314, Word);
HOT178(0x08BD2A80u, func_08BD2A80, Word);
HOT178(0x08BD2B14u, func_08BD2B14, Word);
HOT178(0x08BDD978u, func_08BDD978, Word);
HOT178(0x08BDD9DCu, func_08BDD9DC, Word);
HOT178(0x08BF0C9Cu, func_08BF0C9C, Word);
HOT178(0x08C01F20u, func_08C01F20, Word);
HOT178(0x08C1B4D8u, func_08C1B4D8, Word);
HOT178(0x08C24838u, func_08C24838, Word);
// HOT178(0x08C3181Cu, func_08C3181C, Word);  // no comparable synthetic case yet
// HOT178(0x08C319A4u, func_08C319A4, Word);  // no comparable synthetic case yet
HOT178(0x08C3FBBCu, func_08C3FBBC, Word);
HOT178(0x08C40904u, func_08C40904, Word);
HOT178(0x08C4AD60u, func_08C4AD60, Word);
// HOT178(0x08C55560u, func_08C55560, Word);  // no comparable synthetic case yet
// HOT178(0x08C55594u, func_08C55594, Word);  // no comparable synthetic case yet
// HOT178(0x08C6FE74u, func_08C6FE74, Word);  // no comparable synthetic case yet
// HOT178(0x08C6FEA8u, func_08C6FEA8, Word);  // no comparable synthetic case yet
HOT178(0x08C747B4u, func_08C747B4, Word);
HOT178(0x08C747E8u, func_08C747E8, Word);
HOT178(0x08C7481Cu, func_08C7481C, Word);
HOT178(0x08C74850u, func_08C74850, Word);
HOT178(0x08C74968u, func_08C74968, Word);
HOT178(0x08C74ACCu, func_08C74ACC, Word);
HOT178(0x08C7499Cu, func_08C7499C, Word);
HOT178(0x08C749D0u, func_08C749D0, Word);
// HOT178(0x08C766B4u, func_08C766B4, Word);  // no comparable synthetic case yet
HOT178(0x08C7671Cu, func_08C7671C, Word);
HOT178(0x08C7682Cu, func_08C7682C, Word);
HOT178(0x08C76A38u, func_08C76A38, Word);
HOT178(0x08C766E8u, func_08C766E8, Word);
