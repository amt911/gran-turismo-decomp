// Hot batch 174: ten-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_174 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// `0x08A9FCD8(word(self + 0x14), &slot)` with the slot cleared first; the raw result.
u32 query_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    put(rt, slot, 0u);
    return call(rt, ctx, 0x08A9FCD8u, {word(rt, ctx.gpr[4] + 0x14u), slot});
}
// `0x08B7E4CC(word(self + 0x14), 0, a1)`; the raw result.
u32 query_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    return call(rt, ctx, 0x08B7E4CCu, {word(rt, ctx.gpr[4] + 0x14u), 0u, ctx.gpr[5]});
}
u32 sign8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sign16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// `source(self)`, its result stored at self + offset.
void store_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 source, u32 offset) {
    const u32 self = ctx.gpr[4];
    put(rt, self + offset, call(rt, ctx, source, {self}));
}
// The virtual at `slot` of the vtable of `object` called on it.
void call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 slot) {
    call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
}
// `0x08927E44(word(table + 8 + index * 4))`, then the word at `offset` of the result.
void table_entry_word(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 entry = ctx.gpr[5] * 4u + ctx.gpr[4];
    const u32 found = call(rt, ctx, 0x08927E44u, {word(rt, entry + 8u)});
    ctx.gpr[2] = word(rt, found + offset);
}
// A command {kind} posted to the object at word(self + 0x18) (0x088936A4).
void post_kind(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 kind, u32 slot) {
    put(rt, slot, kind);
    call(rt, ctx, 0x088936A4u, {word(rt, ctx.gpr[4] + 0x18u), slot});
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088E4A80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[4] = word(rt, G[4]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x5Cu); call_here(rt, ctx, G[2]); }
void func_088EABA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA4u); call_here(rt, ctx, G[2]); }
void func_0898D9C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x4A8u); ctx.fpr[12] = float_at(rt, G[4] + 0x4B8u); ctx.fpr[1] = float_at(rt, G[4] + 0x4ACu); ctx.fpr[14] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[15] = 0.0f; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[1]))); ctx.fpr[12] = ctx.fpr[14] - ctx.fpr[12]; ctx.fpr[13] = ctx.fpr[0]; ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[0]; jump(ctx, 0x08995064u); }
// 0x089E4EA0: v0 = [self+0x19C] / [self+0x158] (signed quotient; v1 = the numerator), or -1 when the
// numerator is negative or the divisor is non-positive.
void func_089E4EA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 numerator = word(rt, ctx.gpr[4] + 0x19Cu);
    ctx.gpr[3] = numerator;
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (static_cast<s32>(numerator) < 0) return;
    const u32 denominator = word(rt, ctx.gpr[4] + 0x158u);
    if (static_cast<s32>(denominator) <= 0) return;
    divide(ctx, numerator, denominator);
    ctx.gpr[2] = ctx.lo;
}
// 0x089E4EC8: v0 = [self+0x19C] % [self+0x158] (signed remainder; v1 = the numerator), or -1 when the
// numerator is negative or the divisor is non-positive.
void func_089E4EC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 numerator = word(rt, ctx.gpr[4] + 0x19Cu);
    ctx.gpr[3] = numerator;
    ctx.gpr[2] = 0xFFFFFFFFu;
    if (static_cast<s32>(numerator) < 0) return;
    const u32 denominator = word(rt, ctx.gpr[4] + 0x158u);
    if (static_cast<s32>(denominator) <= 0) return;
    divide(ctx, numerator, denominator);
    ctx.gpr[2] = ctx.hi;
}
void func_08AC2F90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 4u); G[5] = G[2]; if (G[2] == 0u) return; G[2] = word(rt, G[4]); G[3] = word(rt, G[2]); G[25] = word(rt, G[3] + 0x34u); G[4] = G[2]; jump(ctx, G[25]); }
void func_08ACCD34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08D00408u); put(rt, 0x08D00408u, G[6]); G[8] = G[7]; G[7] = 0x08D00408u; G[6] = word(rt, G[5] + 0xD0u); G[4] = word(rt, G[5] + 0xB4u); G[5] = word(rt, G[5] + 0xBCu); jump(ctx, 0x08C7AD20u); }
void func_08AD08D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); call_here(rt, ctx, 0x08B1A8D4u); call_here(rt, ctx, 0x08B1AB08u); } G[2] = 0u; }
void func_08B114A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x08B11434u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B10A40u); }
void func_08B120E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08C7B200u); G[4] = G[16] + 0x4D8u; } G[16] = s0; jump(ctx, 0x08B2EE2Cu); }
void func_08BA5290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; if (G[5] == 0u) return; do { const bool skip = G[4] == 0u; G[2] += 1u; if (!skip) { ctx.fpr[0] = float_at(rt, G[6]); put(rt, G[4], bits_of(ctx.fpr[0])); } G[4] += 4u; } while (G[5] != G[2]); }
void func_08BA52E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; if (G[5] == 0u) return; do { const bool skip = G[4] == 0u; G[2] += 1u; if (!skip) { ctx.fpr[0] = float_at(rt, G[6]); put(rt, G[4], bits_of(ctx.fpr[0])); } G[4] += 4u; } while (G[5] != G[2]); }
void func_08BEF150(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0u; if (G[5] == 0u) return; do { const bool skip = G[4] == 0u; G[2] += 1u; if (!skip) { ctx.fpr[0] = float_at(rt, G[6]); put(rt, G[4], bits_of(ctx.fpr[0])); } G[4] += 4u; } while (G[5] != G[2]); }
void func_08C55D4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { put(rt, G[4], 0x08CDB174u); G[3] = 0x08CDB088u; G[2] = G[4]; G[4] += 8u; put(rt, G[2] + 8u, G[3]); put(rt, G[2] + 4u, 0u); jump(ctx, 0x08B6543Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_174
} // namespace gt::game

#define HOT174(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_174::name, gt::ReturnKind::kind)
// HOT174(0x088E4A80u, func_088E4A80, Word);  // no comparable synthetic case yet
// HOT174(0x088EABA0u, func_088EABA0, Word);  // no comparable synthetic case yet
HOT174(0x0898D9C0u, func_0898D9C0, Word);
HOT174(0x089E4EA0u, func_089E4EA0, Word);
HOT174(0x089E4EC8u, func_089E4EC8, Word);
// HOT174(0x08AC2F90u, func_08AC2F90, Word);  // no comparable synthetic case yet
// HOT174(0x08ACCD34u, func_08ACCD34, Word);  // no comparable synthetic case yet
// HOT174(0x08AD08D8u, func_08AD08D8, Word);  // no comparable synthetic case yet
// HOT174(0x08B114A4u, func_08B114A4, Word);  // no comparable synthetic case yet
// HOT174(0x08B120E0u, func_08B120E0, Word);  // no comparable synthetic case yet
HOT174(0x08BA5290u, func_08BA5290, Word);
HOT174(0x08BA52E8u, func_08BA52E8, Word);
HOT174(0x08BEF150u, func_08BEF150, Word);
// HOT174(0x08C55D4Cu, func_08C55D4C, Word);  // no comparable synthetic case yet
