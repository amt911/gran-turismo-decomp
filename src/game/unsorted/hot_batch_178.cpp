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

void func_0881FB28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08CE2ACCu); G[8] = word(rt, 0x08CE2ACCu); G[3] = word(rt, G[5]); G[2] = word(rt, G[5] + 0xCu); G[6] = word(rt, G[5] + 4u); G[7] = word(rt, G[5] + 8u); G[4] = (G[4] << 4) + G[8]; put(rt, G[4] + 0xCu, G[2]); put(rt, G[4], G[3]); put(rt, G[4] + 4u, G[6]); put(rt, G[4] + 8u, G[7]); }
void func_0885F3C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x0885F3C0u); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44BCu; } G[16] = s0; jump(ctx, 0x088D8B20u); }
void func_08863D58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088638B0u); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44DCu; } G[16] = s0; jump(ctx, 0x088D8CA8u); }
void func_088646E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08863D8Cu); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44A0u; } G[16] = s0; jump(ctx, 0x088D8F8Cu); }
void func_08864A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x0886473Cu); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44A0u; } G[16] = s0; jump(ctx, 0x088D8F8Cu); }
void func_088659D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08864B60u); G[5] = word(rt, G[16]); G[4] = word(rt, G[5] + 0x5ACu); G[5] += 0x44DCu; } G[16] = s0; jump(ctx, 0x088D8CA8u); }
void func_088E412C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); G[4] &= 0xFFu; if (G[4] != 0u) { call_here(rt, ctx, 0x08B09760u); G[2] = 1u; } else { call_here(rt, ctx, 0x08B0976Cu); } }
void func_089167B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = G[4] + 0x60u; G[16] = G[4]; ctx.fpr[12] = float_at(rt, G[4] + 0x18u); call_here(rt, ctx, 0x089164E8u); ctx.fpr[0] = float_at(rt, G[16] + 0x18u); put(rt, G[16] + 0xA0u, bits_of(ctx.fpr[0])); } G[16] = s0; }
void func_08917F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[6] = (G[6] << 2) + G[5]; G[16] = G[4]; G[5] = word(rt, G[6] + 8u); call_here(rt, ctx, 0x08928194u); G[2] = G[16]; } G[16] = s0; }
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
void func_08961374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4]); for (;;) { if (G[3] == G[4]) return; G[2] = word(rt, G[3] + 8u); if (G[5] == G[2]) { G[5] = G[3]; jump(ctx, 0x08BDFFD0u); return; } G[3] = word(rt, G[3]); } }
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
void func_08A8DB94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[8] = G[7]; G[16] = G[4]; G[7] = G[6]; G[6] = G[5] + 0x20u; call_here(rt, ctx, 0x08A8D308u); G[2] = G[16]; } G[16] = s0; }
void func_08AC0160(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6450u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08AC00D8u); G[4] = G[16] + 4u; } G[16] = s0; jump(ctx, 0x08B28BE0u); }
// Searches the six-entry table at 0x08CFFD90 (stride 0x1C) for a0 == entry[0]: on a hit tail-calls
// 0x08B28C44 with the entry's +8 field, after six misses tail-calls 0x08B1B99C.
void func_08AC69C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = 0x08CFFD90u; G[3] = 0u; G[6] = 6u; for (;;) { G[2] = word(rt, G[5]); G[3] += 1u; if (G[4] == G[2]) { G[4] = word(rt, G[5] + 8u); jump(ctx, 0x08B28C44u); return; } G[5] += 0x1Cu; if (G[3] == G[6]) break; } jump(ctx, 0x08B1B99Cu); }
void func_08AEEE1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; G[8] = G[7]; G[6] = G[5]; G[7] = G[2]; G[5] = 0u; G[9] = 0u; G[10] = 0u; call_with(rt, ctx, 0x08AEED10u, 0x10u); }
void func_08B14EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; call_here(rt, ctx, 0x08C7A868u); G[4] = G[2]; } if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 0u; return; } jump(ctx, 0x08B1830Cu); }
void func_08B14F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; call_here(rt, ctx, 0x08C7A878u); G[4] = G[2]; } if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = 0u; return; } jump(ctx, 0x08B1830Cu); }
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
void func_08C3181C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08C31414u); G[6] = G[2]; G[4] = G[16]; G[7] = G[3]; } G[16] = s0; jump(ctx, 0x08C317F4u); }
void func_08C319A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08C31504u); G[6] = G[2]; G[4] = G[16]; G[7] = G[3]; } G[16] = s0; jump(ctx, 0x08C3197Cu); }
void func_08C55560(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C55594(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C6FE74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C6FEA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = word(rt, G[2] - 0xCu) + G[16]; call_here(rt, ctx, G[5]); G[2] = G[16]; } G[16] = s0; }
void func_08C766B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = G[7]; call_here(rt, ctx, 0x08C765E8u); put(rt, G[16], G[2]); } G[16] = s0; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_178
} // namespace gt::game

#define HOT178(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_178::name, gt::ReturnKind::kind)
// HOT178(0x0881FB28u, func_0881FB28, Word);  // no comparable synthetic case yet
// HOT178(0x0885F3C8u, func_0885F3C8, Word);  // no comparable synthetic case yet
// HOT178(0x08863D58u, func_08863D58, Word);  // no comparable synthetic case yet
// HOT178(0x088646E4u, func_088646E4, Word);  // no comparable synthetic case yet
// HOT178(0x08864A40u, func_08864A40, Word);  // no comparable synthetic case yet
// HOT178(0x088659D0u, func_088659D0, Word);  // no comparable synthetic case yet
HOT178(0x088E412Cu, func_088E412C, Word);
// HOT178(0x089167B4u, func_089167B4, Word);  // no comparable synthetic case yet
// HOT178(0x08917F78u, func_08917F78, Word);  // no comparable synthetic case yet
HOT178(0x0893A0D0u, func_0893A0D0, Word);
HOT178(0x08944388u, func_08944388, Word);
// HOT178(0x08961374u, func_08961374, Word);  // no comparable synthetic case yet
HOT178(0x089E4DE0u, func_089E4DE0, Word);
// HOT178(0x08A8DB94u, func_08A8DB94, Word);  // no comparable synthetic case yet
// HOT178(0x08AC0160u, func_08AC0160, Word);  // no comparable synthetic case yet
// HOT178(0x08AC69C0u, func_08AC69C0, Word);  // no comparable synthetic case yet
// HOT178(0x08AEEE1Cu, func_08AEEE1C, Word);  // no comparable synthetic case yet
// HOT178(0x08B14EC0u, func_08B14EC0, Word);  // no comparable synthetic case yet
// HOT178(0x08B14F64u, func_08B14F64, Word);  // no comparable synthetic case yet
HOT178(0x08B63614u, func_08B63614, Word);
HOT178(0x08B727A4u, func_08B727A4, Word);
HOT178(0x08B75D14u, func_08B75D14, Word);
// HOT178(0x08B76A8Cu, func_08B76A8C, Word);  // no comparable synthetic case yet
HOT178(0x08BAA4ACu, func_08BAA4AC, DoubleWord);
// HOT178(0x08C3181Cu, func_08C3181C, Word);  // no comparable synthetic case yet
// HOT178(0x08C319A4u, func_08C319A4, Word);  // no comparable synthetic case yet
// HOT178(0x08C55560u, func_08C55560, Word);  // no comparable synthetic case yet
// HOT178(0x08C55594u, func_08C55594, Word);  // no comparable synthetic case yet
// HOT178(0x08C6FE74u, func_08C6FE74, Word);  // no comparable synthetic case yet
// HOT178(0x08C6FEA8u, func_08C6FEA8, Word);  // no comparable synthetic case yet
// HOT178(0x08C766B4u, func_08C766B4, Word);  // no comparable synthetic case yet
