// Hot batch 177: twelve-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_177 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// `find(self, key)`; the word at `offset` of what it returns, 0 when it returns nothing.
void find_member_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 find, u32 key, u32 offset) {
    const u32 found = call(rt, ctx, find, {ctx.gpr[4], key});
    u32 value = 0u;
    if (found != 0u) value = word(rt, found + offset);
    ctx.gpr[2] = value;
}
// `find(self, key)`; sets the byte at `offset` of what it returns to 1 (v0 is 1 then, else 0).
void find_and_mark(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 find, u32 key, u32 offset) {
    const u32 found = call(rt, ctx, find, {ctx.gpr[4], key});
    if (found != 0u) {
        ctx.gpr[2] = 1u;
        set_byte(rt, found + offset, 1u);
    }
}
void base_then_state_two(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B0CE58u, {self});
    put(rt, self, 2u);
    ctx.gpr[2] = self;
}
// `callee(self, key)`; returns self.
void call_with_key(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee, u32 key) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, callee, {self, key});
    ctx.gpr[2] = self;
}
// `0x08B88F44(self, word(source + 0x14) + offset)`; returns self.
void copy_from_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B88F44u, {self, word(rt, ctx.gpr[5] + 0x14u) + offset});
    ctx.gpr[2] = self;
}
// `0x08AF1378(word(self + 4))`; returns that member plus `offset`.
void member_plus(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08AF1378u, {word(rt, self + 4u)});
    ctx.gpr[2] = word(rt, self + 4u) + offset;
}
// When `enable` is set, member 4 receives `make(self)`.
void set_member_from(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 make) {
    const u32 self = ctx.gpr[4];
    if (ctx.gpr[5] != 0u) put(rt, self + 4u, call(rt, ctx, make, {self}));
}
// `0x08AE3BE8(word(self + 0x98), &{kind, value})`.
void post_command(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind, u32 slot) {
    const u32 value = ctx.gpr[5];
    put(rt, slot, kind);
    put(rt, slot + 4u, value);
    call(rt, ctx, 0x08AE3BE8u, {word(rt, ctx.gpr[4] + 0x98u), slot});
}

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap). The
// callers rule out a zero divisor.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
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

u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08875584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = sext(load8(G[5]), 8u); GuestFrame frame(ctx, 0x10u); G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x0887552Cu); G[3] = G[2]; } G[2] = G[3]; }
void func_088755B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = sext(load8(G[5]), 8u); GuestFrame frame(ctx, 0x10u); G[3] = 1u; if (G[2] != 0u) { call_here(rt, ctx, 0x0887552Cu); G[3] = G[2]; } G[2] = G[3]; }
void func_0888B85C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); G[2] = 0x1Cu; put(rt, frame.at(8u), G[5]); G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(0xCu), G[6]); G[4] = word(rt, G[4] + 0x18u); call_here(rt, ctx, 0x088936A4u); }
void func_08909B30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[5]); call_here(rt, ctx, 0x08AF26F0u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08909AF0u); }
void func_08918340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = frame.at(0u); G[4] = word(rt, G[4] + 0xCu); put(rt, frame.at(0u), bits_of(ctx.fpr[12])); put(rt, frame.at(4u), bits_of(ctx.fpr[13])); put(rt, frame.at(8u), bits_of(ctx.fpr[14])); put(rt, frame.at(0xCu), bits_of(ctx.fpr[15])); call_here(rt, ctx, 0x08927758u); }
// 0x0891A660: calls the virtual method at word(word(a0) + 0x44) on a0, then tail-calls 0x089262EC with
// a0 = word(a0 + 0x1F8).
void func_0891A660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0x44u); G[16] = G[4]; call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x1F8u); } G[16] = s0; jump(ctx, 0x089262ECu); }
void func_08A8DBF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = G[5]; G[7] = 2u; G[5] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A8DB94u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); }
void func_08A8DC28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = G[5]; G[7] = 4u; G[5] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A8DB94u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); }
void func_08A8DC58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = G[5]; G[7] = 6u; G[5] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A8DB94u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); }
void func_08A8DC88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[6] = G[5]; G[7] = 0u; G[5] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A8DB94u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); }
void func_08AA5DB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[3] = G[5] & 0xFFFFu; G[2] = G[3] >> 8; G[5] = frame.at(0u); G[6] = 2u; store8(frame.at(1u), G[2]); store8(frame.at(0u), G[3]); call_here(rt, ctx, 0x08AA5D2Cu); }
void func_08AA643C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = frame.at(0u); G[6] = 2u; call_here(rt, ctx, 0x08AA61D8u); G[2] = load8(frame.at(1u)); G[3] = load8(frame.at(0u)); G[2] = (G[2] << 8) | G[3]; }
void func_08ABCE64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08ABCD8Cu); call_here(rt, ctx, 0x08ABBBB8u); G[2] = high_half(0x08CFFAA8u); G[4] = word(rt, 0x08CFFAA8u); call_here(rt, ctx, 0x08ABC584u); } jump(ctx, 0x08ABC69Cu); }
// 0x08AECFA4: (word(a0 + 0x2094) + a1) / word(a0 + 0x2098), with the remainder subtracted from the divisor and
// the result clamped to word(a0 + 0x209C) - a1; 0 when the divisor is 0.
void func_08AECFA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t divisor = word(rt, self + 0x2098u);
    if (divisor == 0u) { ctx.gpr[2] = 0u; return; }
    const std::uint32_t numerator = word(rt, self + 0x2094u) + ctx.gpr[5];
    const std::int32_t span = static_cast<std::int32_t>(word(rt, self + 0x209Cu)) - static_cast<std::int32_t>(ctx.gpr[5]);
    divide(ctx, numerator, divisor);
    const std::int32_t available = static_cast<std::int32_t>(divisor) - static_cast<std::int32_t>(ctx.hi);
    ctx.gpr[2] = static_cast<std::uint32_t>(span < available ? span : available);
}
void func_08B1202C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x1840u); G[6] = G[5]; G[7] = 0u; G[5] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B26B74u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B24DB4u); }
void func_08B65C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_with(rt, ctx, 0x08B62100u, 0x10u); G[2] = word(rt, G[2]); G[3] = 0u; if (G[2] != 0u) G[3] = word(rt, G[2]); G[2] = G[3]; }
void func_08BEF08C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] != G[5]) { do { G[3] = G[4] + 4u; if (G[2] != 0u) { ctx.fpr[0] = float_at(rt, G[4]); put(rt, G[2], bits_of(ctx.fpr[0])); } G[4] = G[3]; G[2] += 4u; } while (G[3] != G[5]); } }
void func_08C318A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B8C5D4u); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08C31878u); }
void func_08C31B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08C31474u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08C31B00u); }
void func_08C31C34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08C314BCu); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08C31C08u); }
void func_08C31D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B8C590u); G[5] = G[2]; G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08C31D10u); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_177
} // namespace gt::game

#define HOT177(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_177::name, gt::ReturnKind::kind)
HOT177(0x08875584u, func_08875584, Word);
HOT177(0x088755B4u, func_088755B4, Word);
// HOT177(0x0888B85Cu, func_0888B85C, Word);  // no comparable synthetic case yet
// HOT177(0x08909B30u, func_08909B30, Word);  // no comparable synthetic case yet
// HOT177(0x08918340u, func_08918340, Word);  // no comparable synthetic case yet
// HOT177(0x0891A660u, func_0891A660, Word);  // no comparable synthetic case yet
// HOT177(0x08A8DBF8u, func_08A8DBF8, Word);  // no comparable synthetic case yet
// HOT177(0x08A8DC28u, func_08A8DC28, Word);  // no comparable synthetic case yet
// HOT177(0x08A8DC58u, func_08A8DC58, Word);  // no comparable synthetic case yet
// HOT177(0x08A8DC88u, func_08A8DC88, Word);  // no comparable synthetic case yet
// HOT177(0x08AA5DB4u, func_08AA5DB4, Word);  // no comparable synthetic case yet
// HOT177(0x08AA643Cu, func_08AA643C, Word);  // no comparable synthetic case yet
// HOT177(0x08ABCE64u, func_08ABCE64, Word);  // no comparable synthetic case yet
HOT177(0x08AECFA4u, func_08AECFA4, Word);
// HOT177(0x08B1202Cu, func_08B1202C, Word);  // no comparable synthetic case yet
HOT177(0x08B65C84u, func_08B65C84, Word);
// HOT177(0x08BEF08Cu, func_08BEF08C, Word);  // no comparable synthetic case yet
// HOT177(0x08C318A0u, func_08C318A0, Word);  // no comparable synthetic case yet
// HOT177(0x08C31B2Cu, func_08C31B2C, Word);  // no comparable synthetic case yet
// HOT177(0x08C31C34u, func_08C31C34, Word);  // no comparable synthetic case yet
// HOT177(0x08C31D3Cu, func_08C31D3C, Word);  // no comparable synthetic case yet
